"""Verify reconstructed x86-64 Mach-O functions against the pinned Mac build."""
import csv
import hashlib
import json
import os
import re
import struct
import subprocess
from dataclasses import dataclass
from pathlib import Path
from tempfile import TemporaryDirectory

import capstone
try:
    import lief
except ImportError as exc:
    raise SystemExit("Mac matching needs LIEF: install requirements-mac.txt") from exc

import mac_scope
from scope import load_overrides


@dataclass(frozen=True)
class Reference:
    name: str
    size: int
    digest: str
    literals: dict
    original: bytes | None = None


def body_digest(build, address, code):
    prefix = b"c5d-mac-body-v1\0" + bytes.fromhex(build) + struct.pack("<Q", address)
    return hashlib.sha256(prefix + code).hexdigest()


def sdk_names(module, image):
    path = module.names / "sdk_vtables.csv"
    names = {}
    if path.is_file():
        with path.open(newline="") as f:
            for row in csv.DictReader(f):
                linkage = row.get("linkage")
                if not linkage:
                    continue  # a display-only name does not identify an ABI signature
                slot = re.fullmatch(r"sdk:\w+\[(\d+)\]@(0x[\da-fA-F]+)", row["source"])
                addr = int(row["address"], 16)
                if not slot:
                    raise ValueError(f"{path}: invalid vtable source for {addr:#x}")
                ptr = int(slot[2], 16) + 8 * int(slot[1])
                if bytes(image.get_content_from_virtual_address(ptr, 8)) != struct.pack("<Q", addr):
                    raise ValueError(f"{path}: wrong vtable pointer for {addr:#x}")
                if addr in names and names[addr] != linkage:
                    raise ValueError(f"{path}: ambiguous identity for {addr:#x}")
                names[addr] = linkage
    return names


def game_references(module, exe, build, addresses):
    image = mac_scope.verified_image(exe, build)
    names = sdk_names(module, image)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    rows = mac_scope.scope_rows(image, load_overrides(module.scope_overrides), md)
    const = image.get_section("__TEXT", "__const")
    pool = bytes(const.content) if const is not None else b""
    md.detail = True
    refs = {}
    for r in rows:
        addr = int(r["entry"], 16)
        if addr not in addresses:
            continue
        label = r["symbol"] or names.get(addr)
        if r["scope"] != "game" or r["pending_callees"] != 0 or not label or "|" in label:
            raise ValueError(f"{addr:#x}: needs an identified, measured game function without callees")
        size = r["body_size"]
        data = bytes(image.get_content_from_virtual_address(addr, size))
        if len(data) != size:
            raise ValueError(f"{addr:#x}: incomplete executable body")
        literals = {}
        for ins in md.disasm(data, addr):
            for op in ins.operands:
                if op.type != capstone.x86.X86_OP_MEM or op.mem.base != capstone.x86.X86_REG_RIP or op.size != 16:
                    continue
                target = ins.address + ins.size + op.mem.disp
                if const is None or not const.virtual_address <= target <= const.virtual_address + const.size - 16:
                    continue
                offset = target - const.virtual_address
                literal = pool[offset:offset + 16]
                if pool.find(literal) == offset and pool.find(literal, offset + 1) == -1:
                    literals[hashlib.sha256(literal).hexdigest()] = target
        refs[addr] = Reference(label, size, body_digest(build, addr, data), literals, data)
    if set(addresses) - refs.keys():
        raise ValueError("one or more requested addresses are absent from the Mac function-start table")
    return refs


def write_references(path, build, refs):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(("build_sha256", "address", "name", "size", "body_sha256", "literal16_targets"))
        for addr, ref in sorted(refs.items()):
            literals = {digest: hex(va) for digest, va in ref.literals.items()}
            w.writerow((build, hex(addr), ref.name, ref.size, ref.digest,
                        json.dumps(literals, sort_keys=True, separators=(",", ":")) if literals else ""))


def read_references(path, build):
    refs = {}
    with path.open(newline="") as f:
        for r in csv.DictReader(f):
            addr = int(r["address"], 16)
            if r["build_sha256"] != build or addr in refs:
                raise ValueError(f"{path}: wrong build or duplicate entry {addr:#x}")
            literals = {key: int(va, 16) for key, va in json.loads(r["literal16_targets"] or "{}").items()}
            refs[addr] = Reference(r["name"], int(r["size"]), r["body_sha256"], literals)
    return refs


def relocated_text(obj, object_data, section, address, symbols, literals):
    """Resolve Mach-O x86_64 relocation_info entries against the original data targets."""
    code = bytearray(section.content)
    if not section.numberof_relocations:
        return code
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    # RIP addressing has a disp32 even for SSE loads carrying an operand-size
    # prefix. Capstone 5 can report disp_size=2 there; verify its offset and the
    # actual relocation width independently.
    rip = {i.address + i.disp_offset: i for i in md.disasm(bytes(code), 0)
           if 0 < i.disp_offset <= i.size - 4 and any(o.type == capstone.x86.X86_OP_MEM and
                                       o.mem.base == capstone.x86.X86_REG_RIP for o in i.operands)}
    sections, object_symbols = list(obj.sections), list(obj.symbols)
    for index in range(section.numberof_relocations):
        # r_address is section-relative. Decode the raw records because LIEF
        # 0.17 can associate an internal literal relocation with the wrong section.
        off, flags = struct.unpack_from("<II", object_data, section.relocation_offset + index * 8)
        reference, kind = flags & 0xffffff, flags >> 28
        external = bool(flags & (1 << 27))
        ins = rip.pop(off, None)
        if ins is None or not flags & (1 << 24) or (flags >> 25) & 3 != 2:
            raise ValueError("unsupported text relocation")
        addend, = struct.unpack_from("<i", code, off)
        if not external:
            if kind != 1 or not 1 <= reference <= len(sections):
                raise ValueError("unsupported internal relocation")
            literal_section = sections[reference - 1]
            pos = section.virtual_address + off + 4 + addend - literal_section.virtual_address
            if (literal_section.name != "__literal16" or literal_section.segment_name != "__TEXT" or
                    pos < 0 or pos % 16 or pos + 16 > literal_section.size):
                raise ValueError("expected a complete aligned 16-byte literal")
            digest = hashlib.sha256(bytes(literal_section.content[pos:pos + 16])).hexdigest()
            if digest not in literals:
                raise ValueError("literal has no unique verified target in the original")
            target = literals[digest]
        else:
            if reference >= len(object_symbols):
                raise ValueError("invalid external symbol index")
            name = object_symbols[reference].name
            if kind not in (1, 3) or name not in symbols:
                raise ValueError(f"unsupported or unmapped data relocation for {name}")
            target = symbols[name] + addend
        if kind == 3:  # X86_64_RELOC_GOT_LOAD
            # Darwin ld relaxes a GOT load of a defined, non-preemptible symbol
            # to LEA of that symbol's address (x86_64/reloc.h).
            enc = bytes(ins.bytes)
            if (addend or len(enc) != 7 or enc[0] not in (0x48, 0x4c) or
                    enc[1] != 0x8b or enc[2] & 0xc7 != 5):
                raise ValueError(f"unsupported GOT load for {name}")
            code[ins.address + 1] = 0x8d
        disp = target - (address + off + 4)
        if not -(1 << 31) <= disp < 1 << 31:
            raise ValueError("data target is outside the signed RIP-relative range")
        struct.pack_into("<i", code, off, disp)
    return code


def compiler_command():
    root = Path(os.environ.get("C5D_MAC_LLVM") or Path(__file__).resolve().parents[1] / "build/mac/llvm-7.0.0")
    compiler = root / "bin/clang++"
    if not compiler.is_file():
        raise ValueError("install the Mac compiler with: bash .github/ci/mac_compiler.sh build/mac/llvm-7.0.0")
    sdk = subprocess.check_output(["xcrun", "--sdk", "macosx", "--show-sdk-path"], text=True).strip()
    return [str(compiler), "-target", "x86_64-apple-macos10.11.6", "-O3", "-march=nehalem",
            "-fno-omit-frame-pointer", "-isysroot", sdk, "-nostdinc++", "-isystem", str(root / "include/c++/v1")]


def compiled_body(source, include_dir, address, symbols, ref, compiler):
    with TemporaryDirectory() as work:
        obj = Path(work) / "function.o"
        subprocess.run([*compiler, "-I", str(include_dir), "-c", str(source), "-o", str(obj)], check=True)
        object_data = obj.read_bytes()
        image = lief.parse(object_data)
        if (not isinstance(image, lief.MachO.Binary) or
                image.header.file_type != lief.MachO.Header.FILE_TYPE.OBJECT or
                image.header.cpu_type != lief.MachO.Header.CPU_TYPE.X86_64):
            raise ValueError("expected an x86-64 Mach-O object")
        sections = [(i, s) for i, s in enumerate(image.sections, 1)
                    if s.name == "__text" and s.segment_name == "__TEXT"]
        if len(sections) != 1:
            raise ValueError("expected one text section")
        index, text = sections[0]
        defined = [s for s in image.symbols if s.numberof_sections == index]
        if len(defined) != 1 or defined[0].value != text.virtual_address:
            raise ValueError("expected exactly one text definition at section start")
        symbol = defined[0].name
        if symbols.get(symbol) != address:
            raise ValueError(f"{symbol}: compiled symbol is missing or maps to another address")
        if symbol != ref.name:
            raise ValueError(f"expected linkage name {ref.name}, compiled {symbol}")
        code = relocated_text(image, object_data, text, address, symbols, ref.literals)
        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
        body = mac_scope.measured_body(list(md.disasm_lite(bytes(code), address)), len(code), {address})
        if not body or not body[1]:
            raise ValueError("compiled text is not a fully measured, call-free body")
        return symbol, bytes(code[:body[0]])


def source_address(path):
    m = re.fullmatch(r"f_([0-9a-f]+)\.cpp", path.name)
    if not m:
        raise ValueError(f"{path.name}: expected a per-address Mac source")
    return int(m[1], 16)


def match(args, module, exe, build, sources, symbols, record_status):
    if args.around or args.around_from or args.flag or args.only or args.all_files:
        raise SystemExit("Mac matching supports --addr, source paths, --fingerprints, --status-out and -v.")
    if args.addr and args.sources:
        raise SystemExit("Choose addresses or source paths for the Mac match.")
    if args.addr:
        sources = [module.src / "auto" / f"f_{a:x}.cpp" for a in dict.fromkeys(args.addr)]
    elif args.sources:
        sources = [Path(p).resolve() for p in args.sources]
    addresses = {source_address(s) for s in sources}
    if not addresses or len(addresses) != len(sources):
        raise ValueError("expected one source per requested Mac address")
    if args.fingerprints:
        refs = read_references(module.data / "mac-body-hashes.csv", build)
        if not args.addr and not args.sources and refs.keys() != addresses:
            raise ValueError("full build sources differ from the Mac reference manifest")
    else:
        refs = game_references(module, exe, build, addresses)
    results = {}
    compiler = compiler_command()
    for source in sources:
        addr = source_address(source)
        if addr not in refs:
            raise ValueError(f"{addr:#x}: missing trusted Mac reference")
        ref = refs[addr]
        symbol, code = compiled_body(source, module.root / "include", addr, symbols, ref, compiler)
        digest = body_digest(build, addr, code)
        exact = code == ref.original if ref.original is not None else digest == ref.digest
        status = "MATCH" if len(code) == ref.size and exact else "DIFF"
        print(f"{status} {symbol} @{addr:#x} ({ref.size} bytes)")
        if args.verbose and status == "DIFF":
            print(f"  compiled {len(code)} bytes, digest {digest}; original digest {ref.digest}")
        results[addr] = (symbol, status, ref.size, module.rel(source))
    if args.status_out:
        record_status(results, Path(args.status_out))
    elif not args.addr and not args.sources:
        record_status(results, module.build / "status.csv")
    return int(any(r[1] != "MATCH" for r in results.values()))
