"""Queue and verify exported, straight-line x86-64 functions in the Mac game."""
import csv
import hashlib
import re
import subprocess
from dataclasses import dataclass
from pathlib import Path
from tempfile import NamedTemporaryFile, TemporaryDirectory

try:
    import capstone
    import lief
except ImportError as exc:
    raise SystemExit("Mac function tools need: python3 -m pip install -r requirements-mac.txt") from exc

import scope

# These owners and free functions have been identified in the game and its SDK.
GAME_CLASSES = ("CvWorldBuilderMap", "CvWorldBuilderMapModData", "CvWorldBuilderMapTypeDesc",
                "CvWorldBuilderMapTypeGroup", "ModType", "ModDataEntry", "FAutoArchive")
GAME_METHOD = re.compile(r"^__ZNK?(?:" + "|".join(f"{len(c)}{c}" for c in GAME_CLASSES) + r")\d")
GAME_FUNCTIONS = {"__Z11CvAssertDlgPKcS0_jRbS0_"}


@dataclass(frozen=True)
class Leaf:
    address: int
    symbol: str
    code: bytes


def decoder():
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    return md


def leaf_body(md, data, address):
    """Return the entire body through its single ret. Only NOP alignment may follow."""
    end = None
    consumed = 0
    for ins in md.disasm(data, address):
        consumed += ins.size
        if end is not None:
            if ins.id != capstone.x86.X86_INS_NOP:
                return None
        elif ins.mnemonic == "ret" and not ins.operands:
            end = consumed
        elif any(ins.group(g) for g in (capstone.CS_GRP_JUMP, capstone.CS_GRP_CALL,
                                        capstone.CS_GRP_RET, capstone.CS_GRP_INT,
                                        capstone.CS_GRP_IRET, capstone.CS_GRP_BRANCH_RELATIVE)):
            return None
        else:
            for op in ins.operands:
                if op.type == capstone.x86.X86_OP_MEM:
                    mem = op.mem
                    # lea reg, [index*scale] is arithmetic on an input register.
                    # With a displacement, an index-only operand can address a global.
                    scaled_index = ins.id == capstone.x86.X86_INS_LEA and mem.index and mem.disp == 0
                    if (mem.segment or mem.base in (capstone.x86.X86_REG_RIP, capstone.x86.X86_REG_EIP)
                            or (not mem.base and not scaled_index)):
                        return None
                if op.type == capstone.x86.X86_OP_IMM and op.imm >= 0x100000000:
                    return None
    if end is None or consumed != len(data):
        return None
    return bytes(data[:end])


def read_leaves(path, sha256, overrides_path):
    try:
        data = path.read_bytes()
    except OSError as exc:
        raise SystemExit(f"Cannot read Mac executable: {exc}. Run c5d --module mac setup.") from exc
    if hashlib.sha256(data).hexdigest() != sha256:
        raise SystemExit("Mac executable SHA-256 differs from config.json. Run c5d --module mac setup.")
    image = lief.parse(data)
    if (not isinstance(image, lief.MachO.Binary) or
            image.header.cpu_type != lief.MachO.Header.CPU_TYPE.X86_64 or
            image.header.file_type != lief.MachO.Header.FILE_TYPE.EXECUTE):
        raise SystemExit("Expected an x86-64 Mach-O executable.")
    text = image.get_section("__TEXT", "__text")
    if text is None or image.function_starts is None:
        raise SystemExit("Missing __TEXT,__text or LC_FUNCTION_STARTS in the Mac executable.")
    start = text.virtual_address
    stop = start + text.size
    starts = [image.imagebase + off for off in image.function_starts.functions
              if start <= image.imagebase + off < stop]
    symbols = {}
    for s in image.exported_symbols:
        if start <= s.value < stop:
            symbols[s.value] = s.name if s.value not in symbols else ""  # skip aliases
    excluded = [(lo, hi) for lo, hi, kind in scope.load_overrides(overrides_path) if kind != "game"]
    md = decoder()
    leaves = {}
    content = text.content
    for address, limit in zip(starts, starts[1:] + [stop]):
        symbol = symbols.get(address, "")
        if not GAME_METHOD.match(symbol) and symbol not in GAME_FUNCTIONS:
            continue
        if any(address < hi and lo < limit for lo, hi in excluded):
            continue
        code = leaf_body(md, bytes(content[address - start:limit - start]), address)
        if code:
            leaves[address] = Leaf(address, symbol, code)
    return leaves


def queue_rows(leaves):
    return [dict(entry=f"0x{a:x}", size=len(leaf.code), name=leaf.symbol, conv="x86_64-sysv",
                 depth=0, cluster=f"0x{a:x}", pending_callees=0)
            for a, leaf in sorted(leaves.items())]


def write_queue(rows, path):
    fields = ("entry", "size", "name", "conv", "depth", "cluster", "pending_callees")
    path.parent.mkdir(parents=True, exist_ok=True)
    f = NamedTemporaryFile(mode="w", newline="", dir=path.parent, delete=False)
    tmp = Path(f.name)
    try:
        with f:
            writer = csv.DictWriter(f, fields, lineterminator="\n")
            writer.writeheader()
            writer.writerows(rows)
        tmp.replace(path)
    finally:
        tmp.unlink(missing_ok=True)


def write_bundle(leaf, module, worker):
    address = f"0x{leaf.address:x}"
    filename = f"f_{leaf.address:x}"
    src = module.rel(module.src / "auto" / (filename + ".cpp"))
    syms = module.rel(module.symbols_dir / "auto" / (filename + ".txt"))
    path = module.build / "tasks" / f"{leaf.address:x}" / "TASK.md"
    path.parent.mkdir(parents=True, exist_ok=True)
    listing = [f"{ins.address:x}  {ins.mnemonic} {ins.op_str}".rstrip()
               for ins in decoder().disasm(leaf.code, leaf.address)]
    path.write_text("\n".join([
        f"# Mac function {address}", "", f"Exported symbol: {leaf.symbol}",
        f"Body size: {len(leaf.code)} bytes. ABI: x86-64 macOS.", "",
        f"Write C++ in {src}. Record the address and exported symbol in {syms}.",
        "Use modules/mac/include/ for Mac class declarations. Mark names with the source tags",
        "from CONTRIBUTING.md. Keep disassembly, game bytes and this bundle local.",
        f"Check with: python3 tools/c5d.py --module mac --worker {worker} match --addr {address} -v",
        "Report a successful match before committing.", "", "## Local disassembly", "", "```",
        *listing, "```", "",
    ]), encoding="utf-8")
    return path, src


def compiled_body(source, symbol, include_dir):
    """One function per object. Refuse unresolved text relocations and extra code."""
    with TemporaryDirectory() as work:
        obj = Path(work) / "function.o"
        subprocess.run(["clang++", "-target", "x86_64-apple-macos10.11.6", "-O2",
                        "-fno-omit-frame-pointer", "-I", str(include_dir), "-c",
                        str(source), "-o", str(obj)], check=True)
        image = lief.parse(obj)
        # MH_OBJECT has one unnamed segment. Its sections carry the final segment names.
        text = image.get_section("__text")
        if text is None or text.segment_name != "__TEXT" or text.numberof_relocations:
            raise ValueError("compiled function has no text or requires a text relocation")
        section_id = next(i for i, s in enumerate(image.sections, 1)
                          if s.name == "__text" and s.segment_name == "__TEXT")
        names = [s for s in image.symbols if s.numberof_sections == section_id]
        if len(names) != 1 or names[0].name != symbol or names[0].value != text.virtual_address:
            raise ValueError(f"expected a single text definition named {symbol}")
        body = leaf_body(decoder(), bytes(text.content), text.virtual_address)
        if body is None:
            raise ValueError("compiled text is outside the supported straight-line leaf subset")
        return body
