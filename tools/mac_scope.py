"""Identify game-owned entry points in the pinned x86-64 Steam Mach-O."""
import bisect
import csv
import hashlib
import re
import struct
from collections import Counter, defaultdict
from pathlib import Path

from scope import load_overrides


# SDK and engine owners. Match whole Itanium identifiers: e.g. the Firaxis
# Database wrapper is in scope, but the SQLite implementation it calls is not.
GAME_OWNERS = set("""
Database Localization Modding Civ5GameApp ModType ModEnum ModDataEntry
ControlBase UITextureInfo UIQuad ButtonControlBase ButtonControl EditBoxControl
CheckBoxControl RadioButtonControl GridButtonControl SliderControl TextButtonControl
ColorBoxButtonControl ColorBoxControl ScrollAnim SlideAnim FlipAnim AlphaAnim
LuaContext FAutoArchive FAutoVariableBase FDataStream FSerialization FStringA
FStringW FCriticalSection FDebugHelper FMemoryStream TempHeap FIFileSystem
FILogFileMgr FTimer FCallStack FCRC FNetSession FNetLobbySteam FAudioSystemMiles
""".split())
FREE_EXPORTS = set("""
__Z11CvAssertDlgPKcS0_jRbS0_ __Z10FireMallocmPKciii __Z20FireMallocNoTrackingmPKci
__Z27FireMallocAlignedNoTrackingmmPKci __Z18FireFreeNoTrackingPv __Z25FireFreeAlignedNoTrackingPv
_FStringA_GetStringInitData _FStringW_GetStringInitData _GetTempHeap
""".split())
RTTI_BINDINGS = {f"__ZTVN10__cxxabiv1{kind}E" for kind in
                 ("17__class_type_info", "20__si_class_type_info", "21__vmi_class_type_info")}


def owner_name(encoded):
    """Read the first length-prefixed identifier in an Itanium type or member name."""
    match = re.match(r"(?:__Z)?N?K?([1-9][0-9]{0,3})", encoded)
    if not match:
        return ""
    size = int(match[1])
    name = encoded[match.end():match.end() + size]
    return name if len(name) == size and re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", name) else ""


def game_owner(name):
    return name in GAME_OWNERS or bool(re.fullmatch(r"(?:Cv|cv)[A-Z][A-Za-z0-9_]*", name))


def game_export(symbol):
    return (symbol in FREE_EXPORTS or
            (symbol.startswith("__ZN") and game_owner(owner_name(symbol))) or
            symbol.startswith(("__ZlsR11FDataStream", "__ZrsR11FDataStream")))


def vtable_slots(image, starts):
    """Primary Itanium tables with a dyld-bound class_type_info and offset-to-top zero."""
    section = image.get_section("__DATA", "__const")
    if section is None:
        return {}
    base = section.virtual_address
    words = struct.unpack_from(f"<{section.size // 8}Q", section.content)
    types = {}
    external_slots = set()
    for bind in image.bindings:
        if bind.has_symbol and bind.symbol.name in ("___cxa_pure_virtual", "___cxa_deleted_virtual"):
            external_slots.add(bind.address)
        if not bind.has_symbol or bind.symbol.name not in RTTI_BINDINGS or bind.addend != 16:
            continue
        pos, remainder = divmod(bind.address - base, 8)
        if remainder or not 0 <= pos < len(words) - 1:
            continue
        ptr = words[pos + 1]
        raw, terminator, _ = bytes(image.get_content_from_virtual_address(ptr, 256)).partition(b"\0")
        types[bind.address] = raw.decode("ascii", "replace") if terminator else ""

    owners = defaultdict(set)
    evidence = {}
    for pos in range(1, len(words) - 1):
        type_name = types.get(words[pos])
        # Secondary vtables have a negative offset-to-top. Other pointers to
        # typeinfo (e.g. base class descriptors) are not table headers.
        offset_to_top = words[pos - 1]
        if type_name is None or 0 < offset_to_top < 1 << 63:
            continue
        owner = owner_name(type_name)
        slot = 0
        while pos + 1 + slot < len(words):
            address = words[pos + 1 + slot]
            if base + (pos + 1 + slot) * 8 in external_slots:
                slot += 1
                continue
            if address not in starts:
                break
            owners[address].add(owner)
            if offset_to_top == 0:
                evidence.setdefault(address, f"{type_name} vtable 0x{base + (pos + 1) * 8:x} slot {slot}")
            slot += 1
    # A shared implementation or an unrecognized type is insufficient evidence
    # if the same address is also used by a library's table.
    results = {}
    for address, detail in evidence.items():
        if all(map(game_owner, owners[address])):
            results[address] = ("game", detail)
        elif all(n in {"boost", "tbb", "nlohmann"} or re.fullmatch(r"icu_\d+", n) for n in owners[address]):
            results[address] = ("excluded", detail)
    return results


def measured_body(instructions, span, starts):
    """Return (size, call-free) for one contiguous, fully accounted-for body.

    Reject undecodable bytes, computed jumps, and fallthrough beyond the bound.
    Internal branch destinations must be instruction starts. Drop trailing NOPs.
    """
    if not instructions or sum(i[1] for i in instructions) != span:
        return None
    code = {pc: (size, op, args) for pc, size, op, args in instructions}
    first = instructions[0][0]
    limit = first + span
    todo, seen = [first], set()
    call_free = True
    while todo:
        pc = todo.pop()
        if pc in seen:
            continue
        if pc not in code:
            return None
        seen.add(pc)
        size, op, args = code[pc]
        if op in ("ret", "retq"):
            continue
        if op.startswith("call"):
            call_free = False
        if op.startswith(("j", "loop")):
            try:
                target = int(args, 0)
            except ValueError:
                return None
            if first <= target < limit:
                todo.append(target)
            elif op == "jmp" and target in starts:
                call_free = False  # tail transfer to another recorded function
            else:
                return None  # could be a split function or an unaccounted-for tail
            if op == "jmp":
                continue
        if op in ("int", "int1", "int3", "into", "hlt", "ud0", "ud1", "ud2", "syscall", "sysret",
                  "sysenter", "sysexit", "iret", "iretd", "iretq", "retf", "retfq", "ljmp", "lcall",
                  "xabort", "xbegin"):
            return None
        todo.append(pc + size)
    if any(pc not in seen and op != "nop" for pc, (_, op, _) in code.items()):
        return None
    return max(pc + code[pc][0] for pc in seen) - first, call_free


def tail_thunk(instructions):
    """Recognize simple jump shims, including frame setup and this adjustments."""
    body = [(op, args) for _, _, op, args in instructions if op != "nop"]
    if not body or body[-1][0] != "jmp":
        return False
    for op, args in body[:-1]:
        if (op, args) in {("push", "rbp"), ("mov", "rbp, rsp"), ("pop", "rbp"), ("endbr64", "")}:
            continue
        if op in ("lea", "sub", "add") and args.startswith("rdi, "):
            continue
        return False
    return True


# LEA r64, [RIP + disp32]. The byte pattern is only a prefilter. Confirm each
# candidate at a decoded instruction boundary before using its source path.
RIP_LEA = re.compile(rb"(?=([\x48-\x4f]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]....))", re.S)
GAME_PATH = re.compile(rb"/Port/((?:Civ5/Src/App/|FirePlace/(?:FireEngine2|FireGrafix|FireWire|FireWorks)/)[A-Za-z0-9_/.-]+\.(?:cpp|mm))$")
GAME_ID = re.compile(rb"(TXT_KEY|AS2D|AS3D|GAMEOPTION|CIVILIZATION)_[A-Z0-9_]+$")


def game_string_refs(image, text, code, starts, ends, md):
    cstrings = image.get_section("__TEXT", "__cstring")
    if cstrings is None:
        return {}
    strings = {}
    for string in re.finditer(rb"[^\x00]+", bytes(cstrings.content)):
        path = GAME_PATH.search(string[0])
        target = cstrings.virtual_address + string.start()
        if path:
            strings[target] = ("game", "source_file", path[1].decode("ascii"))
        elif identifier := GAME_ID.fullmatch(string[0]):
            # Record the evidence address and kind, without publishing string contents.
            strings[target] = ("game", "game_identifier", f"{identifier[1].decode('ascii')} at 0x{target:x}")
        elif b"/SDKs/Granny/source/" in string[0] and string[0].endswith(b".cpp"):
            strings[target] = ("excluded", "library_source", "Granny SDK")
    candidates = defaultdict(dict)
    base = text.virtual_address
    for match in RIP_LEA.finditer(code):
        pc = base + match.start()
        target = pc + 7 + struct.unpack_from("<i", match[1], 3)[0]
        index = bisect.bisect_right(starts, pc) - 1
        if target in strings and index >= 0 and pc + 7 <= ends[starts[index]]:
            candidates[starts[index]][pc] = strings[target]
    evidence = {}
    for address, refs in candidates.items():
        span = code[address - base:ends[address] - base]
        for pc, size, mnemonic, _ in md.disasm_lite(span, address):
            if size == 7 and mnemonic == "lea" and pc in refs:
                category, kind, detail = refs[pc]
                evidence.setdefault(address, (category, kind, f"{detail} referenced at 0x{pc:x}"))
                if category == "excluded":
                    evidence[address] = (category, kind, f"{detail} referenced at 0x{pc:x}")
                    break
    return evidence


def scope_rows(image, overrides, md):
    text = image.get_section("__TEXT", "__text")
    if text is None or image.function_starts is None:
        raise ValueError("Missing text section or LC_FUNCTION_STARTS")
    base = text.virtual_address
    stop = base + text.size
    starts = sorted({image.imagebase + off for off in image.function_starts.functions
                     if base <= image.imagebase + off < stop})
    ends = dict(zip(starts, starts[1:] + [stop]))
    code = bytes(text.content)
    symbols = defaultdict(set)
    for symbol in image.exported_symbols:
        if symbol.value in ends:
            symbols[symbol.value].add(symbol.name)
    slots = vtable_slots(image, ends)
    embedded_data = []
    if image.data_in_code:
        for item in image.data_in_code.entries:
            lo = base + item.offset - text.offset
            if base <= lo < stop:
                embedded_data.append((lo, lo + item.length))
    embedded_data.sort()
    data_ends = [hi for _, hi in embedded_data]
    refs = game_string_refs(image, text, code, starts, ends, md)
    rows = []
    for address in starts:
        end = ends[address]
        index = bisect.bisect_right(data_ends, address)
        has_data = index < len(embedded_data) and embedded_data[index][0] < end
        names = sorted(symbols.get(address, ()))
        category, reason, detail = "unreviewed", "", ""
        ranges = {kind for lo, hi, kind in overrides if address < hi and lo < end}
        if ranges - {"game"}:
            category, reason, detail = "excluded", "override", "|".join(sorted(ranges - {"game"}))
        elif any(lo <= address < hi and kind == "game" for lo, hi, kind in overrides):
            category, reason, detail = "game", "override", "scope_overrides.txt"
        elif names and all(game_export(n) for n in names):
            category, reason, detail = "game", "export", names[0]
        elif names and all(n.startswith(("_lua_", "_luaL_", "_luaopen_", "_sqlite3_")) for n in names):
            category, reason, detail = "excluded", "library_export", names[0]
        elif not names and address in slots and slots[address][0] == "excluded":
            category, reason, detail = "excluded", "library_vtable", slots[address][1]
        elif not names and not has_data and address in refs:
            category, reason, detail = refs[address]
        elif not names and address in slots:
            category, reason, detail = "game", "vtable", slots[address][1]
        body = None
        if category == "game" and not has_data:
            instructions = list(md.disasm_lite(code[address - base:end - base], address))
            if sum(i[1] for i in instructions) == end - address and tail_thunk(instructions):
                category, reason, detail = "excluded", "jump_thunk", ""
            else:
                body = measured_body(instructions, end - address, ends)
        rows.append(dict(entry=f"0x{address:x}", symbol="|".join(names), scope=category,
                         evidence=reason, detail=detail, body_size=body[0] if body else None,
                         pending_callees=0 if body and body[1] else None))
    return rows


def sdk_queue_names(path, image):
    """Read the SDK name map and check each recorded vtable slot against the image."""
    names = {}
    if path is None or not path.is_file():
        return names
    with path.open(newline="", encoding="utf-8") as fh:
        for row in csv.DictReader(fh):
            slot = re.fullmatch(r"sdk:\w+\[(\d+)\]@(0x[\da-fA-F]+)", row["source"])
            address = int(row["address"], 16)
            if slot is None:
                raise ValueError(f"{path}: invalid SDK slot for {address:#x}")
            location = int(slot[2], 16) + 8 * int(slot[1])
            pointer = bytes(image.get_content_from_virtual_address(location, 8))
            if pointer != struct.pack("<Q", address):
                raise ValueError(f"{path}: vtable slot does not point to {address:#x}")
            if address in names and names[address] != row["name"]:
                raise ValueError(f"{path}: conflicting names for {address:#x}")
            names[address] = row["name"]
    return names


def run(path, expected, overrides_path, output_dir, sdk_names_path=None):
    try:
        import capstone
        import lief
    except ImportError as exc:
        raise SystemExit("Mac scope needs Capstone and LIEF. See modules/mac/README.md.") from exc
    try:
        data = Path(path).read_bytes()
    except OSError as exc:
        raise SystemExit(f"Cannot read Mac executable: {exc}. Run c5d --module mac setup.") from exc
    if hashlib.sha256(data).hexdigest() != expected:
        raise SystemExit("Mac executable SHA-256 differs from config.json.")
    image = lief.parse(data)
    if (not isinstance(image, lief.MachO.Binary) or
            image.header.cpu_type != lief.MachO.Header.CPU_TYPE.X86_64 or
            image.header.file_type != lief.MachO.Header.FILE_TYPE.EXECUTE):
        raise SystemExit("Expected an x86-64 Mach-O executable.")
    sdk_names = sdk_queue_names(sdk_names_path, image)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    rows = scope_rows(image, load_overrides(overrides_path), md)
    game = [r for r in rows if r["scope"] == "game"]
    output_dir.mkdir(parents=True, exist_ok=True)
    for filename, selected in (("scope-audit.csv", rows), ("in-scope.csv", game)):
        with (output_dir / filename).open("w", newline="", encoding="utf-8") as fh:
            writer = csv.DictWriter(fh, ("entry", "symbol", "scope", "evidence", "detail",
                                         "body_size", "pending_callees"), lineterminator="\n")
            writer.writeheader()
            writer.writerows(selected)
    queue = [r for r in game if r["body_size"] is not None]
    with (output_dir / "mac-queue.csv").open("w", newline="", encoding="utf-8") as fh:
        writer = csv.writer(fh, lineterminator="\n")
        writer.writerow(("entry", "size", "name", "conv", "depth", "cluster", "pending_callees"))
        for r in queue:
            name = r["symbol"] or sdk_names.get(int(r["entry"], 16)) or f"FUN_{r['entry'][2:]}"
            writer.writerow((r["entry"], r["body_size"], name,
                             "x86_64-sysv", 0, r["entry"], r["pending_callees"]))
    counts = Counter(r["scope"] for r in rows)
    print(f"{len(rows):,} recorded starts: {len(game):,} in scope, "
          f"{counts['excluded']:,} excluded, {counts['unreviewed']:,} unreviewed.")
    print(f"{len(queue):,} have measured sizes for mac-queue.csv. Wrote all three CSVs to {output_dir}")
    return 0
