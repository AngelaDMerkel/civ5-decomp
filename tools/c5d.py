"""civ5-decomp command-line tool.

    python tools/c5d.py env       check the toolchain
    python tools/c5d.py analyze   import and analyze the exe in Ghidra headless,
                                  then export build/functions.csv
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

import config

ROOT = config.ROOT
if __name__ == "__main__":
    # The module decides every path below, so it is picked before anything is loaded:
    # --module X, or the module of a qualified address on the command line (db:0x...).
    _mid = config.module_from_argv(sys.argv[1:])
    if _mid:
        os.environ["C5D_MODULE"] = _mid
    _build = config.build_from_argv(sys.argv[1:])     # --build 2014: a legacy build (view-only)
    if _build:
        os.environ["C5D_BUILD"] = _build
CFG = config.load()        # config.json overlaid with config.local.json (see tools/config.py)
M = config.module()        # the binary worked on: modules/<id>/ files, build/<id>/ output

GAME_EXE = Path(CFG.get("game_dir") or "<run c5d setup>") / CFG["target_exe"]
GHIDRA = Path(CFG.get("ghidra_dir") or "<run c5d setup>")
HEADLESS = GHIDRA / "support" / "analyzeHeadless.bat"
MSVC_CL = Path(CFG.get("msvc_bin") or "<run c5d setup>") / "cl.exe"
PROJ_DIR = ROOT / CFG["ghidra_project_dir"]
PROJ_NAME = CFG["ghidra_project_name"]
BUILD = M.build


def addr_arg(text):
    """An address on the command line: 0x10001234, or qualified as db:0x10001234. A
    qualified one must be in the module this run works on (see --module)."""
    mid, a = config.split_addr(text)
    if mid and mid != M.id:
        sys.exit(f"{text}: this run works on {M.id}; for {mid} use `c5d --module {mid} ...`, or "
                 "give only qualified addresses so the module comes from them")
    return a


def fn_label(a):
    """How a function is printed: plain for the exe, module-qualified otherwise."""
    return f"0x{a:08x}" if M.id == config.DEFAULT_MODULE else f"{M.id}:0x{a:08x}"


def ok(flag, label, detail=""):
    print(f"  [{'ok' if flag else '!!'}] {label}" + (f": {detail}" if detail else ""))
    return flag


def cmd_env(_args):
    good = True
    print("Target")
    good &= ok(GAME_EXE.is_file(), "game exe", str(GAME_EXE))

    print("Ghidra")
    good &= ok(HEADLESS.is_file(), "analyzeHeadless", str(HEADLESS))
    java = shutil.which("java")
    ver = ""
    if java:
        r = subprocess.run([java, "-version"], capture_output=True, text=True)
        m = re.search(r'version "([^"]+)"', r.stderr)
        ver = m.group(1) if m else r.stderr.strip()
    major = int(ver.split(".")[0]) if ver[:2].isdigit() else 0
    good &= ok(major >= 17, "java >= 17", ver or "not found")

    print("Compiler (needs Visual C++ 2008 SP1, cl 15.00.30729)")
    if MSVC_CL.is_file():
        r = subprocess.run([str(MSVC_CL)], capture_output=True, text=True)
        banner = (r.stderr or r.stdout).splitlines()[0] if (r.stderr or r.stdout) else "?"
        good &= ok("15.00" in banner, "cl.exe", banner)
    else:
        good &= ok(False, "cl.exe", f"not found at {MSVC_CL}")

    print("\nAll good." if good else "\nSome checks failed (see [!!] above).")
    return 0 if good else 1


def run_headless(cmd, **kwargs):
    r"""Run Ghidra's analyzeHeadless.bat. Python's default way of starting a .bat
    mangles the quoting of any argument with parentheses, and the script's argument
    loop then fails on it ("\Steam\steamapps\common\Sid was unexpected at this
    time" for a game under C:\Program Files (x86)). So build cmd's command line
    here: /s strips only the outer quotes, and every argument stays quoted."""
    if os.name != "nt":
        return subprocess.run(cmd, **kwargs)
    for a in cmd:
        if '"' in a or "%" in a or "!" in a:
            sys.exit(f"can't pass this path to Ghidra's launcher (it contains \", % or !): {a}")
    line = '"' + " ".join(f'"{a}"' for a in cmd) + '"'
    return subprocess.run(f'{os.environ.get("COMSPEC", "cmd.exe")} /d /s /c {line}', **kwargs)


def cmd_analyze(args):
    if not HEADLESS.is_file():
        sys.exit(f"Ghidra not found: {HEADLESS}")
    PROJ_DIR.mkdir(exist_ok=True)
    BUILD.mkdir(parents=True, exist_ok=True)
    # Ghidra's own export. Everyone works from the committed data/functions.csv so
    # addresses agree across Ghidra versions; maintainers refresh it from this file.
    out_csv = BUILD / "functions.csv"
    have_project = (PROJ_DIR / f"{PROJ_NAME}.gpr").exists() and ghidra_has_program(M.file)

    # one Ghidra project; each module's binary is its own program in it
    cmd = [str(HEADLESS), str(PROJ_DIR), PROJ_NAME]
    if have_project and not args.reimport:
        cmd += ["-process", CFG["target_exe"], "-noanalysis"]
    else:
        cmd += ["-import", str(GAME_EXE), "-overwrite"]
    cmd += [
        "-scriptPath", str(ROOT / "tools" / "ghidra"),
        "-postScript", "ExportFunctions.py", str(out_csv),
        "-log", str(BUILD / "ghidra_analyze.log"),
    ]
    print(" ".join(f'"{c}"' if " " in c else c for c in cmd), flush=True)
    return run_headless(cmd).returncode


def ghidra_has_program(name):
    """True if the Ghidra project already holds a program called `name`."""
    index = PROJ_DIR / f"{PROJ_NAME}.rep" / "idata" / "~index.dat"
    try:
        return name.encode() in index.read_bytes()
    except OSError:
        return False


def cmd_dump(args):
    if not (PROJ_DIR / f"{PROJ_NAME}.gpr").exists() or not ghidra_has_program(M.file):
        sys.exit(f"{M.file} isn't in the Ghidra project yet; run `python tools/c5d.py"
                 + ("" if M.id == config.DEFAULT_MODULE else f" --module {M.id}") + " analyze` first.")
    out = BUILD / "dump"
    addrs = [f"0x{addr_arg(x):08x}" for x in args.addrs]
    cmd = [str(HEADLESS), str(PROJ_DIR), PROJ_NAME,
           "-process", CFG["target_exe"], "-noanalysis", "-readOnly",
           "-scriptPath", str(ROOT / "tools" / "ghidra"),
           "-postScript", "DumpFunctions.py", str(out), *addrs]
    r = run_headless(cmd, capture_output=True, text=True)
    for line in r.stdout.splitlines():
        if "DumpFunctions:" in line:
            print(line.split("DumpFunctions:", 1)[1].strip())
    return r.returncode


# ---------------------------------------------------------------- match

def load_symbols():
    """symbols.txt + symbols/**/*.txt -> {name: address}.

    Workers each write their own symbols/auto/f_<addr>.txt so parallel tasks
    never edit the same file."""
    files = [M.symbols_txt] + sorted(M.symbols_dir.rglob("*.txt"))
    if not M.legacy:
        clashes = {}
        syms = read_symbol_files(files, clashes)
        _warn_symbol_clashes(clashes)
        return syms
    # The shared symbol files hold current-build addresses: each is translated (names
    # with no twin dropped), and the legacy-only files join them. A name listed with two
    # different addresses resolves to the last file read, so files are read in the order
    # they had in the legacy build (by legacy address), which keeps its results exactly.
    import addrmap
    am = addrmap.load(M.addrmap)
    back = {n: o for n, o in am.funcs.items()}

    def key(f, base):
        rel = f.relative_to(base)
        if rel.parent.name == "auto" and f.stem.startswith("f_"):
            a = _addr_of(f)
            if base == M.symbols_dir:
                a = back.get(a, a)
            return (rel.parent.as_posix(), f"f_{a:08x}")
        return (rel.parent.as_posix(), f.name)

    ordered = sorted([(key(f, M.symbols_dir), f, True) for f in files[1:]] +
                     [(key(f, M.legacy_symbols), f, False) for f in M.legacy_symbols.rglob("*.txt")])
    syms = am.to_legacy(read_symbol_files([M.symbols_txt]))
    for _k, f, shared in ordered:
        part = read_symbol_files([f])
        syms.update(am.to_legacy(part) if shared else part)
    return syms


def read_symbol_files(files, clashes=None):
    """clashes, if given, collects {name: {address: [file, ...]}} for names given two addresses."""
    syms = {}
    seen = {}
    for f in files:
        if not f.exists():
            continue
        for line in f.read_text().splitlines():
            line = line.split("#", 1)[0].strip()
            if line:
                addr, name = line.split(None, 1)
                name, va = name.strip(), int(addr, 16)
                if clashes is not None:
                    seen.setdefault(name, {}).setdefault(va, []).append(f)
                syms[name] = va
    if clashes is not None:
        clashes.update({n: by for n, by in seen.items() if len(by) > 1})
    return syms


_clashes_warned = False


def _warn_symbol_clashes(clashes):
    """One name at two addresses: the combined build uses only the last, so the other
    file's function DIFFs in verify though it matched alone. Warned once per run."""
    global _clashes_warned
    if not clashes or _clashes_warned:
        return
    _clashes_warned = True
    print(f"WARNING: {len(clashes)} symbol name(s) mapped to more than one address; "
          "rename one side (e.g. add an address suffix):", file=sys.stderr)
    for name, by in sorted(clashes.items()):
        print(f"  {name}", file=sys.stderr)
        for va, fs in sorted(by.items()):
            print(f"    0x{va:08x}  " + ", ".join(Path(p).name for p in fs), file=sys.stderr)


# ---------------------------------------------------------------- workers

WORKER = None            # set by --worker; isolates build output per worker
CLAIMS = BUILD / "claims"


def work_dir():
    return BUILD / "work" / WORKER if WORKER else BUILD


def claims():
    """{address: worker} for functions currently being worked on."""
    out = {}
    if CLAIMS.exists():
        for f in CLAIMS.glob("*.txt"):
            out[int(f.stem, 16)] = f.read_text().strip()
    return out


def claim(addr, worker):
    CLAIMS.mkdir(parents=True, exist_ok=True)
    (CLAIMS / f"{addr:08x}.txt").write_text(worker)


def release(addr):
    p = CLAIMS / f"{addr:08x}.txt"
    if p.exists():
        p.unlink()


def default_sources():
    """All of src/, minus agent files other workers are still editing (a
    half-written file must not break everyone else's LTCG link)."""
    held = claims()
    out = []
    files = sorted(M.src.rglob("*.cpp"))
    if M.legacy:
        # a function whose code changed has its legacy version in legacy/<build>/src;
        # the shared file is the current build's and would define the same names twice
        import addrmap
        same = addrmap.load(M.addrmap).same
        files = [p for p in files if not (p.parent.name == "auto" and p.stem.startswith("f_")
                                          and _addr_of(p) not in same)]
        files += sorted(M.legacy_src.rglob("*.cpp"))      # plus the legacy-only matches
        # link in the order the legacy build had (LTCG keeps the first copy of an inline
        # function it sees, so the order can change code)
        back = addrmap.load(M.addrmap).funcs

        def key(p):
            base = M.legacy_src if M.legacy_src in p.parents else M.src
            rel = p.relative_to(base)
            if rel.parent.name == "auto" and p.stem.startswith("f_"):
                a = _addr_of(p)
                if base == M.src:
                    a = back.get(a, a)
                return (rel.parent.as_posix(), f"f_{a:08x}.cpp")
            return (rel.parent.as_posix(), p.name)
        files.sort(key=key)
    for p in files:
        if p.parent.name == "auto" and p.stem.startswith("f_"):
            try:
                owner = held.get(int(p.stem[2:], 16))
            except ValueError:
                owner = None
            if owner and owner != WORKER:
                continue
        out.append(p)
    return out


def _addr_of(p):
    try:
        return int(p.stem[2:], 16)
    except ValueError:
        return None


def winsdk_dir():
    """Windows SDK headers/libs: next to the compiler in the Visual C++ for Python
    layout, or wherever `c5d setup` found one (config.local.json "winsdk_dir")."""
    if CFG.get("winsdk_dir"):
        return Path(CFG["winsdk_dir"])
    return Path(CFG["msvc_bin"]).parent.parent / "WinSDK"


def msvc_env():
    vc = Path(CFG["msvc_bin"]).parent            # .../VC
    env = dict(os.environ)
    env["PATH"] = str(vc / "bin") + os.pathsep + env.get("PATH", "")
    env["INCLUDE"] = ";".join(config.winpath(p) for p in
                              [ROOT / "include", M.root / "include",     # shared, then this module's
                               vc / "include", winsdk_dir() / "Include"])
    return config.tool_env(env)


def flags_for(src, base):
    """Apply per-file overrides: a line `// c5d-cflags: -/arch:SSE2 +/Od` in the
    first 40 lines removes (-) or adds (+) flags. The exe was built with
    different settings per source file (e.g. some without /arch:SSE2)."""
    flags = list(base)
    try:
        head = Path(src).read_text(errors="replace").splitlines()[:40]
    except OSError:
        return flags
    for line in head:
        if "c5d-cflags:" in line:
            for tok in line.split("c5d-cflags:", 1)[1].split():
                if tok.startswith("-") and tok[1:] in flags:
                    flags.remove(tok[1:])
                elif tok.startswith("+"):
                    flags.append(tok[1:])
    return flags


def uses_gl(src):
    """False when the file's `// c5d-cflags:` line has `-/GL`: the LTCG build then
    compiles it without /GL, so its code is fixed at compile time, as for the
    original's objects that were not built with /GL (the Rich header counts them:
    most of the exe's C++ objects and all of the db DLL's)."""
    try:
        head = Path(src).read_text(errors="replace").splitlines()[:40]
    except OSError:
        return True
    for line in head:
        if "c5d-cflags:" in line and "-/GL" in line.split("c5d-cflags:", 1)[1].split():
            return False
    return True


OBJ_CACHE = config.BUILD_ROOT / "objcache"   # shared by all workers and modules; see tools/objcache.py
PCH_ROOT = config.BUILD_ROOT / "pch"         # precompiled headers by header list + flags; see tools/pch.py


def pch_apply(src, flags):
    """Add the PCH flags for a file with a `// c5d-pch:` line, building the PCH on first
    use. Returns (flags, PCH object to link or None)."""
    import pch
    if not pch.headers_for(src):
        return list(flags), None
    import objcache
    try:
        return pch.apply(src, flags, PCH_ROOT, MSVC_CL, config.tool_cmd, msvc_env(),
                         config.winpath, objcache.headers_digest(str(ROOT)))
    except RuntimeError as e:
        sys.exit(str(e))


def disasm(code, va):
    try:
        import capstone
    except ImportError:
        return None
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    return [(i.address, i.size, f"{i.mnemonic} {i.op_str}".strip()) for i in md.disasm(code, va)]


def compare_function(image, syms, sym, sec, start, end):
    """Compare one compiled function against the original. Returns a result dict."""
    va = syms[sym.name]
    ours = sec.data[start:end]
    try:
        orig = image.read(va, len(ours))
    except ValueError as e:
        return {"status": "ERROR", "detail": str(e)}

    masked = set()          # byte offsets (function-relative) covered by relocations
    reloc_notes = []
    from binfmt import REL_I386_DIR32, REL_I386_REL32
    for r in sec.relocs:
        if not (start <= r.offset < end):
            continue
        off = r.offset - start
        masked.update(range(off, off + 4))
        addend = int.from_bytes(ours[off:off + 4], "little", signed=True)
        orig_val = int.from_bytes(orig[off:off + 4], "little", signed=True)
        if r.type == REL_I386_REL32:
            actual = (va + off + 4 + orig_val) & 0xFFFFFFFF
        elif r.type == REL_I386_DIR32:
            actual = orig_val & 0xFFFFFFFF
        else:
            reloc_notes.append(("?", off, r.symbol.name, f"reloc type 0x{r.type:x} not checked"))
            continue
        # where should it point?
        target_sym = r.symbol
        if target_sym.section == sec.index:          # label inside our own section
            expected = va + (target_sym.value - start) + addend
        elif target_sym.name in syms:
            expected = syms[target_sym.name] + addend
        else:
            reloc_notes.append(("?", off, target_sym.name, f"unknown symbol; original points at 0x{actual:08x}"))
            continue
        expected &= 0xFFFFFFFF
        if expected == actual:
            reloc_notes.append(("ok", off, target_sym.name, f"0x{actual:08x}"))
        else:
            reloc_notes.append(("BAD", off, target_sym.name,
                                f"we point at 0x{expected:08x}, original at 0x{actual:08x}"))

    byte_diffs = [i for i in range(len(ours)) if i not in masked and ours[i] != orig[i]]
    bad_relocs = [n for n in reloc_notes if n[0] == "BAD"]
    unknown = [n for n in reloc_notes if n[0] == "?"]

    # does the original function continue past our length?
    orig_size = FUNC_SIZES.get(va)
    size_note = ""
    if orig_size is not None and orig_size != len(ours):
        size_note = f"size differs: ours {len(ours)} bytes, original {orig_size} bytes"

    if not byte_diffs and not bad_relocs and not size_note:
        status = "MATCH" if not unknown else "MATCH?"
    else:
        status = "DIFF"
    bad_offsets = {off for state, off, _n, _t in reloc_notes if state == "BAD"}
    return {"status": status, "va": va, "ours": ours, "orig": orig,
            "masked": masked - {o + k for o in bad_offsets for k in range(4)},
            "byte_diffs": byte_diffs, "relocs": reloc_notes, "size_note": size_note,
            "orig_full": image.read(va, orig_size) if orig_size else orig}


FUNC_SIZES = {}


def load_func_sizes():
    FUNC_SIZES.update(config.function_sizes(config.load_functions()))


def print_diff(res):
    ours, orig_full, va = res["ours"], res["orig_full"], res["va"]
    a = disasm(ours, va)
    b = disasm(orig_full, va)
    if a is None or b is None:
        for i in res["byte_diffs"][:16]:
            print(f"      +0x{i:03x}: ours {ours[i]:02x}  orig {res['orig'][i]:02x}")
        return
    width = max((len(t) for _, _, t in a), default=10) + 2
    masked = res["masked"]
    print(f"      {'ours':<{width + 12}}original")
    for k in range(max(len(a), len(b))):
        left = f"{a[k][0] - va:04x} {a[k][2]}" if k < len(a) else ""
        right = f"{b[k][0] - va:04x} {b[k][2]}" if k < len(b) else ""
        both = k < len(a) and k < len(b)
        if both and a[k][2] == b[k][2]:
            mark = "  "
        elif (both and a[k][0] == b[k][0] and a[k][1] == b[k][1]
              and ours[a[k][0] - va:a[k][0] - va + a[k][1]] == orig_full[b[k][0] - va:b[k][0] - va + b[k][1]]
              or both and any(o in masked for o in range(a[k][0] - va, a[k][0] - va + a[k][1]))
              and all(ours[i] == orig_full[i] for i in range(a[k][0] - va, a[k][0] - va + a[k][1])
                      if i not in masked)):
            mark = " r"      # differs only in a relocation that was checked OK
        else:
            mark = "!!"
        print(f"   {mark} {left:<{width + 10}}{right}")


def compile_all(sources, flags):
    """Compile each file normally once: gives the list of functions it defines
    (and is the whole comparison in --obj mode)."""
    import objcache
    from binfmt import CoffObject
    sources = list(sources)
    try:
        objs = objcache.compile_many(OBJ_CACHE, ROOT, config.tool_cmd, MSVC_CL,
                                     [(pch_apply(s, [*flags_for(s, CFG["cflags"]), *flags])[0], s)
                                      for s in sources],
                                     msvc_env(), config.winpath)
    except RuntimeError as e:
        sys.exit(str(e))
    return [(src, CoffObject(obj)) for src, obj in zip(sources, objs)]


def connected_files(per_file, syms, addrs, seeds=()):
    """The files the LTCG result for `addrs` can depend on: the files defining them plus
    everything connected to those through game symbols (a name in the symbol files) that
    one file references and another defines. Callers count as well as callees, because
    LTCG picks a function's calling convention from all of its call sites. Files that
    share no game symbol with the target can't change its code, so they're left out of
    the build. Compiler constants and library code don't connect files (they aren't
    game symbols). Falls back to every file when no file defines an address."""
    by_addr = {}
    for n, a in syms.items():
        by_addr.setdefault(a, set()).add(n)
    wanted = {n for a in addrs for n in by_addr.get(a, ())}
    defines, refs = [], []
    for _src, obj in per_file:
        d, r = set(), set()
        for s in obj.symbols.values():
            if s.name in syms:
                (d if s.section > 0 else r).add(s.name)
        for sec in obj.sections.values():
            for rel in sec.relocs:
                if rel.symbol.name in syms:
                    r.add(rel.symbol.name)
        defines.append(d)
        refs.append(r - d)
    users = {}                                  # name -> files that define or reference it
    for i in range(len(per_file)):
        for n in defines[i] | refs[i]:
            users.setdefault(n, set()).add(i)
    seeds = {Path(s).resolve() for s in seeds}  # files to start from, as well as addrs
    todo = [i for i, d in enumerate(defines)
            if d & wanted or (d and per_file[i][0].resolve() in seeds)]
    if not todo:
        return per_file
    keep = set(todo)
    while todo:
        i = todo.pop()
        nbrs = set()
        for n in defines[i]:                    # its callers and other copies (COMDATs)
            nbrs |= users[n]
        for n in refs[i]:                       # the files defining what it uses
            nbrs |= {j for j in users[n] if n in defines[j]}
        for j in nbrs - keep:
            keep.add(j)
            todo.append(j)
    print(f"building {len(keep)} of {len(per_file)} files (the ones connected to the target; "
          "--all-files builds everything)")
    return [pf for i, pf in enumerate(per_file) if i in keep]


def library_objects(quiet=False):
    """[(source, CoffObject, obj path)] for the module's libraries built from their own
    source (modules/<id>/libs/*/lib.json, tools/libbuild.py), building any that changed.
    A library whose compiler isn't set up (config.local.json) is skipped with a note, so a
    machine or CI job without it matches exactly what it did before."""
    from binfmt import CoffObject
    out = []
    if M.legacy:
        # a library's symbols and local addresses are the current build's; a legacy build
        # (view-only) would need its own `lib identify`, so it's matched without libraries
        return out
    for spec in sorted((M.root / "libs").glob("*/lib.json")):
        name = spec.parent.name
        comp = json.loads(spec.read_text())["compiler"]
        key = CFG.get("compilers", {}).get(comp, {}).get("local_key", f"{comp}_bin")
        if not CFG.get(key):
            if not quiet:
                print(f"library {name}: skipped ({key} not set: `python tools/c5d.py setup --{comp} <dir>`)")
            continue
        import libbuild
        lib, objs = libbuild.build(M, CFG, name)
        out += [(lib.source / f, CoffObject(o), o) for f, o in zip(lib.spec["files"], objs)]
    return out


def _lib_context(libs, src, cache):
    """(object name, library-local addresses) for comparing or placing the functions of
    `src`, a library object's source (both empty for game code): the object, because a
    file static of the same name can be in several of the library's objects; the
    addresses that hold only for the library's own references (its copies of string
    literals, those statics), from its local_symbols.txt."""
    if src not in libs:
        return None, {}
    import libbuild
    lib_name, stem = Path(libs[src]).parent.parent.name, Path(libs[src]).stem
    if lib_name not in cache:
        cache[lib_name] = libbuild.load_local(M, lib_name)
    lib_wide, per_obj = cache[lib_name]
    return Path(libs[src]).name.lower(), {**lib_wide, **per_obj.get(stem, {})}


def ltcg_link(image, syms, sources, per_file, flags, extra_objs=()):
    """/GL + /LTCG link of `sources` (plus prebuilt `extra_objs`) into a throwaway DLL.
    Returns (test_img, lmap)."""
    import ltcg
    from binfmt import PEImage
    exports = image.exports()
    # file statics can't be /INCLUDEd (the linker only sees them inside their object), and
    # asking for one makes a placeholder stub of the same name; they're kept anyway when a
    # kept function in their object uses them
    defined = {s.name for _src, o in per_file for s, *_ in o.functions() if s.storage != 3}
    keep = sorted(n for n in defined
                  if n in exports or (n.startswith("_") and n[1:] in exports))
    ctx = LinkCtx(flags)
    try:
        dll, mapf = ltcg.build(ctx, sources, keep, extra_objs, syms)
        lmap = ltcg.LinkMap(mapf)
        # Targets nothing in src/ calls yet get dropped by /OPT:REF. Re-link
        # forcing just those; called functions keep their LTCG conventions.
        orphans = sorted(n for n in defined
                         if n in syms and n not in lmap.by_name and n not in keep)
        if orphans:
            dll, mapf = ltcg.build(ctx, sources, keep + orphans, extra_objs, syms)
            lmap = ltcg.LinkMap(mapf)
    except RuntimeError as e:
        sys.exit(str(e))
    return PEImage(dll), lmap


def obj_refs_of(sec, start, end):
    """{function offset: (symbol, addend)} from a plain compile, for naming references."""
    return {r.offset - start: (r.symbol.name, int.from_bytes(
                sec.data[r.offset:r.offset + 4], "little", signed=True))
            for r in sec.relocs if start <= r.offset < end}


def fingerprint_mode(args):
    """Fingerprint mode: on request, or automatically when there's no game exe
    (CI). See tools/fingerprint.py."""
    return getattr(args, "fingerprints", False) or not GAME_EXE.is_file()


def cmd_match(args):
    if M.format == "macho":
        import mac_match
        try:
            return mac_match.match(args, M, GAME_EXE, CFG["modules"]["mac"]["sha256"],
                                   default_sources(), load_symbols(), record_status)
        except (ValueError, OSError, subprocess.CalledProcessError) as exc:
            sys.exit(f"Mac match: {exc}")
    from binfmt import CoffObject, PEImage
    load_func_sizes()
    syms = load_symbols()
    fp_mode = fingerprint_mode(args)
    if fp_mode:
        if args.obj:
            sys.exit("--obj needs the game exe; fingerprint mode only runs the LTCG link")
        import fingerprint
        from fingerprint import FingerprintImage
        image = FingerprintImage()
        if image.build_hash != CFG["target_build_hash"]:
            sys.exit(f"{M.rel(fingerprint.CSV_PATH)} was made from a different build than config.json targets")
        print(f"fingerprint mode (no game exe): checking against {M.rel(fingerprint.CSV_PATH)}")
    else:
        image = PEImage(GAME_EXE)
    around = list(args.around or ())
    if args.around_from:
        around += [l.strip() for l in Path(args.around_from).read_text().splitlines() if l.strip()]
    around = [ROOT / a for a in around]
    if around and (args.sources or args.addr or args.obj or args.all_files):
        sys.exit("--around/--around-from can't be combined with sources, --addr, --obj or --all-files")
    sources = [Path(s) for s in args.sources] or default_sources()
    totals = {"MATCH": 0, "MATCH?": 0, "DIFF": 0, "ERROR": 0, "UNVERIFIED": 0}
    results = {}

    per_file = compile_all(sources, args.flag or ())
    # libraries built from their own source (c5d lib) join every LTCG run that isn't limited
    # to named sources; they come last, so where a hand-written file still defines the same
    # address, the library's result is the one recorded
    libs = {}
    if not (args.obj or args.sources or getattr(args, "no_libs", False)):
        libs = {src: obj_path for src, _co, obj_path in library_objects()}
    per_file += [(src, CoffObject(o)) for src, o in libs.items()]
    if args.addr and not args.sources and not args.obj and not getattr(args, "all_files", False):
        per_file = connected_files(per_file, syms, set(args.addr))
    elif around:
        # every function in the files connected to these (not only theirs) is compared
        per_file = connected_files(per_file, syms, set(), seeds=around)
    sources = [src for src, _obj in per_file if src not in libs]
    extra_objs = [libs[src] for src, _obj in per_file if src in libs]
    test_img = lmap = None
    if not args.obj:
        import ltcg
        test_img, lmap = ltcg_link(image, syms, sources, per_file, args.flag or (), extra_objs)

    lib_local = {}
    for src, obj in per_file:
        in_lib = src in libs
        prefer, local = _lib_context(libs, src, lib_local)
        if in_lib and not any(s.name in syms or s.name in local for s, *_ in obj.functions()):
            continue                     # a library file the binary links nothing from
        if lmap is not None:
            lmap.by_name.prefer, lmap.local = prefer, local
        try:
            print(src.resolve().relative_to(ROOT))
        except ValueError:
            print(src)
        for sym, sec, start, end in obj.functions():
            if sym.name not in syms and sym.name not in local:
                if not in_lib:           # most of a library's functions aren't linked: no news
                    print(f"  ----   {sym.name}  (not in symbols.txt, skipped)")
                continue
            if args.only and not any(o in sym.name for o in args.only):
                continue
            va = local.get(sym.name, syms.get(sym.name))
            if args.addr and va not in args.addr:
                continue
            if args.obj:
                res = compare_function(image, syms, sym, sec, start, end)
            elif fp_mode:
                res = ltcg.compare_fp(sym.name, image, va, test_img, lmap, syms,
                                      obj_refs_of(sec, start, end))
            else:
                size = FUNC_SIZES.get(va, end - start)
                res = ltcg.compare(sym.name, image, va, size, test_img, lmap, syms,
                                   obj_refs_of(sec, start, end))
            totals[res["status"]] += 1
            nbytes = len(res["ours"]) if "ours" in res else end - start
            results[va] = (sym.name, res["status"], FUNC_SIZES.get(va, nbytes),
                           str(src.resolve().relative_to(ROOT)) if src.resolve().is_relative_to(ROOT) else str(src))
            print(f"  {res['status']:<6} {sym.name}  @0x{va:08x}  {nbytes} bytes")
            if res["status"] == "ERROR":
                print(f"         {res['detail']}")
                continue
            if res.get("detail"):
                print(f"         {res['detail']}")
            for state, off, name, note in res["relocs"]:
                if state != "ok" or args.verbose:
                    print(f"         ref +0x{off:03x} {name}: {note}")
            if res["size_note"]:
                print(f"         {res['size_note']}")
            if (res["status"] == "DIFF" or args.verbose) and not fp_mode and "orig_full" in res:
                print_diff(res)
            for chk in res.get("eh", ()):
                if chk["state"] != "ok" or args.verbose:
                    print(f"         {chk['label']}: {chk['state']}  {chk['detail']}")
                if chk.get("res") and (chk["state"] == "BAD" or args.verbose):
                    for state, off, name, note in chk["res"]["relocs"]:
                        if state != "ok" or args.verbose:
                            print(f"           ref +0x{off:03x} {name}: {note}")
                    print_diff(chk["res"])
    if not args.obj and not args.only and not args.addr and not around:
        record_status(results)
    if args.status_out and not args.obj and not args.only and not args.addr:
        record_status(results, Path(args.status_out))     # also a partial (--around) run
    if not args.sources and not args.addr and not args.obj and not args.flag and not around:
        # every source went through both compiles (plain and /GL) with the normal flags,
        # so anything else in the cache is stale; see objcache.prune
        import objcache
        n, freed = objcache.prune(OBJ_CACHE)
        if n:
            print(f"pruned {n} stale object(s) from build/objcache ({freed / 1e6:.1f} MB)")
    print(f"\n[{'obj' if args.obj else 'ltcg'}{' fingerprint' if fp_mode else ''} mode]  "
          + "  ".join(f"{k}: {v}" for k, v in totals.items()))
    return 0 if totals["DIFF"] == 0 and totals["ERROR"] == 0 else 1


STATUS_CSV = M.status_csv


def load_status():
    """{address: status} from progress/status.csv."""
    import csv
    out = {}
    if STATUS_CSV.exists():
        with open(STATUS_CSV, newline="") as fh:
            for r in csv.DictReader(fh):
                out[int(r["address"], 16)] = r["status"]
    return out


def record_status(results, path=STATUS_CSV):
    """Replace progress/status.csv (or `path`) with the results of a match run.
    "since" carries over from progress/status.csv."""
    import csv
    import datetime
    path.parent.mkdir(parents=True, exist_ok=True)
    old = {}
    if STATUS_CSV.exists():
        with open(STATUS_CSV, newline="") as fh:
            old = {int(r["address"], 16): r for r in csv.DictReader(fh)}
    today = datetime.date.today().isoformat()
    with open(path, "w", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(["address", "symbol", "status", "bytes", "source", "since"])
        for va in sorted(results):
            name, status, nbytes, src = results[va]
            since = old[va]["since"] if va in old and old[va]["status"] == status else today
            w.writerow([f"0x{va:08x}", name, status, nbytes, src.replace("\\", "/"), since])


def load_names():
    """{address: best-known readable name} from all name sources."""
    import csv
    names = {}
    for r in config.load_functions():
        if not r["name"].startswith("FUN_"):
            names[int(r["entry"], 16)] = r["name"]
    for f in sorted(M.names.glob("*.csv")):
        with open(f, newline="") as fh:
            for r in csv.DictReader(fh):
                names.setdefault(int(r["address"], 16), r["name"])
    for sym, va in load_symbols().items():
        names[va] = sym
    return names


def cmd_fingerprint(_args):
    if M.format == "macho":
        import mac_match
        build = CFG["modules"]["mac"]["sha256"]
        addresses = {mac_match.source_address(p) for p in M.src.rglob("*.cpp")}
        if not addresses:
            sys.exit("No Mac function sources to fingerprint.")
        refs = mac_match.game_references(M, GAME_EXE, build, addresses)
        path = M.data / "mac-body-hashes.csv"
        mac_match.write_references(path, build, refs)
        print(f"Wrote {len(refs)} original Mac function hashes to {M.rel(path)}")
        return 0
    """Write data/fingerprints.csv + .json from the game exe (see tools/fingerprint.py)."""
    import fingerprint
    from binfmt import PEImage
    import eh
    image = PEImage(GAME_EXE)
    rows = config.load_functions()
    n = fingerprint.export(image, rows, CFG["target_build_hash"])
    print(f"wrote {n} fingerprints to {fingerprint.CSV_PATH.relative_to(ROOT)} "
          f"(+ {fingerprint.META_PATH.relative_to(ROOT)})")
    n = eh.export(image, [(int(r["entry"], 16), int(r["size"])) for r in rows],
                  fingerprint.EH_PATH, CFG["target_build_hash"])
    print(f"wrote {n} exception-handling parents to {fingerprint.EH_PATH.relative_to(ROOT)}")
    return 0


def cmd_queue(args):
    import workqueue
    from binfmt import PEImage
    if not (BUILD / "scope.csv").exists():
        sys.exit("run `c5d scope` first")
    rows = workqueue.build(PEImage(GAME_EXE), BUILD / "scope.csv", load_status(), load_names(),
                           BUILD / "queue.csv", callgraph_csv=M.data / "callgraph.csv")
    todo = [r for r in rows if r["status"] != "MATCH"]
    ready = [r for r in todo if r["pending_callees"] == 0]
    from collections import Counter
    conv = Counter(r["conv"] for r in rows)
    print(f"{len(rows)} in-scope functions, {len(rows) - len(todo)} matched, {len(todo)} to do, "
          f"{len(ready)} ready now (all callees done or none)")
    print("conventions: " + ", ".join(f"{k} {v}" for k, v in conv.most_common()))
    print(f"\nnext {args.top}:")
    for r in todo[:args.top]:
        print(f"  {r['entry']} {r['size']:>5}b {r['conv']:<8} depth {r['depth']:<3} "
              f"cluster {r['cluster_size']:<4} {r['name']}")
    return 0


def task_context():
    import csv
    import types
    from binfmt import PEImage
    qcsv = BUILD / "queue.csv"
    if not qcsv.exists():
        sys.exit("run `c5d scope` and `c5d queue` first")
    with open(qcsv, newline="") as fh:
        rows = list(csv.DictReader(fh))
    import classes
    image = PEImage(GAME_EXE)
    symbols_by_addr = {va: n for n, va in load_symbols().items()}
    return types.SimpleNamespace(
        root=ROOT, build=BUILD, image=image, rows=rows,
        by_addr={int(r["entry"], 16): r for r in rows},
        names=load_names(), imports=image.imports(),
        symbols_by_addr=symbols_by_addr,
        classes=classes.ClassIndex(image, config.load_functions(), symbols_by_addr))


def cmd_classes(args):
    """Classes found from vtables (tools/classes.py): the ones with the most unmatched
    members, or one class in full."""
    import classes
    ctx = task_context()
    if args.addr:
        c = ctx.classes.lookup(int(args.addr, 16))
        if c is None:
            sys.exit(f"{args.addr}: not a vtable or a member of a known class")
        print("\n".join(classes.describe(ctx.classes, c, ctx.by_addr)))
    else:
        print("\n".join(classes.report(ctx.classes, ctx.by_addr, args.top)))
    return 0


def pick_tasks(ctx, n, tries, min_size=5, max_size=None, order="size"):
    import tasks
    tried = tasks.attempts_by_addr(BUILD)
    status = load_status()
    held = claims()
    out = []
    for r in ctx.rows:
        a = int(r["entry"], 16)
        if status.get(a) == "MATCH" or int(r["pending_callees"]) or int(r["size"]) < min_size:
            continue
        if (max_size and int(r["size"]) > max_size) or a in held:
            continue
        if len(tried.get(a, [])) >= tries:
            continue
        out.append(r)
        if order == "size" and len(out) >= n:
            break
    if order == "family":
        out = family_order(ctx, out, status)
    return out[:n]


def family_order(ctx, cands, status):
    """Candidates closest to matched code first (tools/families.py). Each returned row
    gets "_family" (the reason) and "_sibling" (most similar matched function)."""
    import families
    from workqueue import read_callgraph
    matched = {a for a, s in status.items() if s == "MATCH"}
    callgraph = read_callgraph(M.data / "callgraph.csv")
    iat = set(ctx.imports)
    rows = {int(r["entry"], 16): r for r in ctx.rows}
    refs_of = {a: set(callgraph.get(a, ())) | families.import_refs(ctx.image, a, int(r["size"]), iat)
               for a, r in rows.items()}       # all functions, so rarity doesn't depend on the filters
    order = sorted(rows)
    pos = {a: i for i, a in enumerate(order)}

    def neighbors(a):
        i = pos[a]
        return [order[j] for j in (i - 1, i + 1) if 0 <= j < len(order)]

    seen = {}

    def class_matched(c):
        if c not in seen:
            seen[c] = bool(ctx.classes.members(c, include_shared=False) & matched)
        return seen[c]

    out = []
    for r, _score, why, sib in families.rank(cands, matched, refs_of, ctx.classes.owning_classes,
                                             class_matched, neighbors):
        r["_family"], r["_sibling"] = why, sib
        out.append(r)
    return out


def prefetch_dumps(addrs):
    missing = [f"0x{a:08x}" for a in addrs if not list((BUILD / "dump").glob(f"{a:08x}_*.txt"))]
    if missing:
        print(f"dumping {len(missing)} function(s) with Ghidra...", flush=True)
        cmd_dump(type("A", (), {"addrs": missing})())


def cmd_task(args):
    import tasks
    ctx = task_context()
    if args.action == "next":
        jobs = pick_and_claim(ctx, args.n, args.tries, args.min_size, args.max_size,
                              lambda i: f"{args.worker_prefix}{i + 1}" if args.worker_prefix
                              else (WORKER or "w1"), args.local, claim_model(args), args.order)
        prefetch_dumps([int(r["entry"], 16) for r, _w in jobs])
        for r, worker in jobs:
            path, src = tasks.write_bundle(ctx, r, ctx.by_addr, ctx.names, ctx.symbols_by_addr,
                                           ctx.imports, worker=worker)
            why = f"  [{r['_family']}]" if r.get("_family") else ""
            print(f"{r['entry']}  {r['size']:>5}b  {r['conv']:<8} {worker:<5} -> {path.relative_to(ROOT)}{why}")
    elif args.action == "check":
        a = addr_arg(args.addr)
        status, out = tasks.check(ctx, a, claims().get(a))
        tasks.log_attempt(BUILD, {"addr": f"0x{a:08x}", "status": status, "agent": "manual",
                                  "time": __import__("time").time()})
        print(out if args.verbose else status)
    else:                                   # release
        import remote
        a = addr_arg(args.addr)
        remote.ServerClaims.from_config(args.local, for_release=True).release(a)
        release(a)
    return 0


def claim_model(args):
    """--model, else "model" in config.local.json. Sent with server claims so a match that
    is merged before it's reported is still credited to it. Warns when there is none."""
    import remote
    m = getattr(args, "model", None) or remote.load_local().get("model", "")
    if not m and not getattr(args, "local", False):
        print("note: no --model given (and no \"model\" in config.local.json); a match merged "
              "before you report it will show as \"unspecified\"", flush=True)
    return m or ""


def pick_and_claim(ctx, n, tries, min_size, max_size, worker_for, local_only=False, model="",
                   order="size"):
    """Pick up to `n` tasks from the local queue and claim each one locally and, when logged
    in, on the server. Functions the server says someone else holds (or that are matched
    there) are skipped for the next candidate. -> [(queue row, worker)]"""
    import remote
    server = remote.ServerClaims.from_config(local_only, model=model)
    out = []
    for r in pick_tasks(ctx, n * 4 + 10, tries, min_size, max_size, order):
        a = int(r["entry"], 16)
        worker = worker_for(len(out))
        if not server.claim(a, worker):
            continue
        claim(a, worker)
        out.append((r, worker))
        if len(out) >= n:
            break
    return out


def cmd_agent(args):
    """Run agent_cmd on N tasks with retries. With --remote, the tasks are claimed from the
    server and each result is reported back, with the token usage the agent printed."""
    import agentusage
    import tasks
    import time
    agent_cmd = CFG.get("agent_cmd")
    if not agent_cmd:
        sys.exit('set "agent_cmd" in config.local.json (a command that reads the task prompt on stdin), '
                 "or use `c5d task next` / `c5d task check` with any agent")
    ctx = task_context()
    if args.remote:
        import remote
        r = remote.Remote()
        body = {"n": args.n, "worker_prefix": "w", "min_size": args.min_size, "model": claim_model(args)}
        if args.max_size:
            body["max_size"] = args.max_size
        jobs = [(row, worker) for row, worker, _path in remote_claim(r, body, ctx)]
    else:
        jobs = pick_and_claim(ctx, args.n, args.tries, args.min_size, args.max_size,
                              lambda _i: WORKER or "w1", args.local, claim_model(args))
        prefetch_dumps([int(row["entry"], 16) for row, _w in jobs])
    summary = []
    for row, worker in jobs:
        a = int(row["entry"], 16)
        diff = None
        status = "ERROR"
        for t in range(args.tries):
            path, _src = tasks.write_bundle(ctx, row, ctx.by_addr, ctx.names, ctx.symbols_by_addr,
                                            ctx.imports, last_diff=diff, worker=worker)
            t0 = time.time()
            out = ""
            try:
                p = subprocess.run(agent_cmd, input=path.read_text(encoding="utf-8"), text=True,
                                   encoding="utf-8", errors="replace",
                                   capture_output=True, cwd=ROOT, timeout=args.timeout)
                out = p.stdout or ""
                (path.parent / f"agent_{t}.log").write_text(out + (p.stderr or ""), encoding="utf-8")
            except subprocess.TimeoutExpired as e:
                out = e.stdout.decode("utf-8", "replace") if isinstance(e.stdout, bytes) else (e.stdout or "")
            usage = agentusage.parse(out)
            agentusage.add(BUILD, a, usage)
            status, diff = tasks.check(ctx, a, worker)
            rec = {"addr": row["entry"], "try": t, "status": status, "agent": agent_cmd[0],
                   "seconds": round(time.time() - t0), "size": int(row["size"]), "time": time.time()}
            if usage:
                rec.update(usage)
            tasks.log_attempt(BUILD, rec)
            tok = (f"  ({usage['tokens_in'] + usage['tokens_cached']:,} in, {usage['tokens_out']:,} out)"
                   if usage else "  (no token usage in the agent's output)")
            print(f"{row['entry']} try {t + 1}: {status}{tok}", flush=True)
            if status == "MATCH":
                break
        if args.remote:
            if status in ("MATCH", "DIFF"):
                remote_report(r, [a])
            else:
                r.call("POST", "/api/release", {"addr": f"0x{a:08x}"})
                release(a)
                print(f"{row['entry']}: {status}, released back to the pool")
        summary.append((row["entry"], status))
    ok = sum(1 for _a, s in summary if s == "MATCH")
    print(f"\nagent run: {ok}/{len(summary)} matched")
    return 0


def reserve_remote(r, body):
    """Reserve functions in this module, returning any incompatible leases."""
    got = r.call("POST", "/api/claim", body)["claims"]
    # A claim names its module; one without a name is the exe (a server from before the
    # modules ignores `module` and hands out exe functions). Claims for another module than
    # this run's are given back at once rather than held unworked for hours.
    wrong = [c for c in got if c.get("module", config.DEFAULT_MODULE) != M.id]
    for c in wrong:
        mid = c.get("module", config.DEFAULT_MODULE)
        try:
            r.call("POST", "/api/release", {"addr": c["addr"], "module": mid})
            print(f"{mid}:{c['addr']}: released (the server handed out a {mid} function to a {M.id} run)")
        except SystemExit as e:
            print(f"{mid}:{c['addr']}: the server handed out a {mid} function and releasing it failed "
                  f"({e}); run `c5d remote status` and release it")
    got = [c for c in got if c not in wrong]
    if wrong and not got:
        sys.exit(f"the server gave no {M.id} functions: it may not know about modules yet "
                 "(see `c5d remote status`)")
    if not got:
        print("nothing available to claim with those filters")
    return got


def remote_claim(r, body, ctx=None):
    """Claim from the server, mirror the claims locally and write a bundle for each.
    -> [(queue row, worker, bundle path)]."""
    import tasks
    got = reserve_remote(r, body)
    if not got:
        return []
    ctx = ctx or task_context()
    prefetch_dumps([int(c["addr"], 16) for c in got])
    out = []
    for c in got:
        a = int(c["addr"], 16)
        claim(a, c["worker"])                       # local claim mirrors the server's
        row = ctx.by_addr.get(a)
        if not row:
            print(f"{c['addr']}: not in your local queue (re-run `c5d queue`?)")
            continue
        path, _src = tasks.write_bundle(ctx, row, ctx.by_addr, ctx.names, ctx.symbols_by_addr,
                                        ctx.imports, worker=c["worker"])
        print(f"{c['addr']}  {row['size']:>5}b  {row['conv']:<8} {c['worker']:<5} -> {path.relative_to(ROOT)}")
        out.append((row, c["worker"], path))
    return out


def remote_report(r, addrs, model=None, tokens_in=None, tokens_out=None, tokens_cached=None, tries=None,
                  only_match=False):
    """Re-check locally (one matcher run for all of `addrs`), then report each. Values not
    given come from each task's usage.json (written by `c5d agent`), then config.local.json's
    "model". With only_match, a DIFF is skipped instead of reported (for sweeping all claims,
    some of which may still be in progress). Returns {addr: status}."""
    import agentusage
    import remote
    import tasks
    import time
    if M.format == "macho":
        from types import SimpleNamespace
        BUILD.mkdir(parents=True, exist_ok=True)
        ctx = SimpleNamespace(root=ROOT)
    else:
        ctx = task_context()
    held = claims()
    by_worker = {}                  # a build leaves out files other workers hold, so one per worker
    for a in addrs:
        by_worker.setdefault(held.get(a) or WORKER, []).append(a)
    statuses, out = {}, ""
    for worker, group in by_worker.items():
        st, o = tasks.check_many(ctx, group, worker)
        statuses.update(st)
        out += o
    reportable = ("MATCH",) if only_match else ("MATCH", "DIFF")
    failed = []
    for a in addrs:
        status = statuses[a]
        tasks.log_attempt(BUILD, {"addr": f"0x{a:08x}", "status": status, "agent": "remote",
                                  "time": time.time()})
        if status not in reportable:
            failed.append(a)
            print(f"0x{a:08x}: local check gave {status}; not reporting")
            continue
        used = agentusage.load(BUILD, a)

        def pick(given, key):
            return used[key] if given is None else given
        m = model or used["model"] or remote.load_local().get("model", "")
        body = {"addr": f"0x{a:08x}", "status": status, "model": m,
                "tokens_in": pick(tokens_in, "tokens_in"), "tokens_out": pick(tokens_out, "tokens_out"),
                "tokens_cached": pick(tokens_cached, "tokens_cached"), "tries": pick(tries, "tries")}
        r.call("POST", "/api/report", body)
        release(a)
        agentusage.reset(BUILD, a)              # counted once; a later re-claim starts from zero
        tok = body["tokens_in"] + body["tokens_cached"] + body["tokens_out"]
        print(f"0x{a:08x}: reported {status} ({m or 'no --model, so the claim model if it has one'}, {tok:,} tokens, {body['tries']} tries)"
              + ("; it counts once it's merged and verify on main confirms it" if status == "MATCH" else ""))
    if failed and not only_match:
        if any(statuses[a] not in ("MATCH", "DIFF") for a in failed):
            print(out)
        sys.exit(f"{len(failed)} of {len(addrs)} not reported (fix the build first)")
    return statuses


def review_files(m=None):
    """Source files marked `// c5d-review: <reason>` in their first 40 lines:
    {path: reason}. A marker means the bytes match but the source uses a trick
    the original surely didn't (a fake match) and should be revisited."""
    out = {}
    for src in sorted((m or M).src.rglob("*.cpp")):
        with open(src, encoding="utf-8", errors="replace") as f:
            for _, line in zip(range(40), f):
                if "c5d-review:" in line:
                    out[src.relative_to(ROOT).as_posix()] = line.split("c5d-review:", 1)[1].strip()
                    break
    return out


def module_progress(m):
    """One module's numbers for PROGRESS.md, or None without its build/<id>/scope.csv."""
    import csv
    import tasks
    from collections import Counter
    scope_csv = m.build / "scope.csv"
    if not scope_csv.exists():
        return None
    with open(scope_csv, newline="") as fh:
        scope = [(int(r["entry"], 16), int(r["size"]), r["category"]) for r in csv.DictReader(fh)]
    game = {a: n for a, n, c in scope if c == "game"}
    status = {}
    if m.status_csv.exists():
        with open(m.status_csv, newline="") as fh:
            status = {int(r["address"], 16): r["status"] for r in csv.DictReader(fh)}
    matched = {a for a, st in status.items() if st == "MATCH" and a in game}
    # libraries built from their own source (modules/<id>/libs/*/lib.json): out of the game
    # totals, counted on their own
    libs = {}
    for spec in sorted((m.root / "libs").glob("*/lib.json")):
        name = spec.parent.name
        fs = {a: n for a, n, c in scope if c == name}
        ok = [a for a in fs if status.get(a) == "MATCH"]
        libs[name] = {"functions": len(fs), "bytes": sum(fs.values()), "matched": len(ok),
                      "matched_bytes": sum(fs[a] for a in ok),
                      "version": json.loads(spec.read_text()).get("version", "")}
    by_status = Counter(st for a, st in status.items() if a in game)
    att = [x for v in tasks.attempts_by_addr(m.build).values() for x in v]
    return {"functions": len(game), "bytes": sum(game.values()), "matched": len(matched),
            "matched_bytes": sum(game[a] for a in matched),
            "open": by_status.get("DIFF", 0) + by_status.get("MATCH?", 0),
            "review": len(review_files(m)), "attempts": len(att),
            "attempts_ok": sum(1 for x in att if x["status"] == "MATCH"), "libs": libs}


def cmd_status(_args):
    """Write PROGRESS.md: the combined numbers, then one section per module (each from its
    build/<id>/scope.csv, modules/<id>/progress/status.csv and local attempts)."""
    def pct(a, b, d):
        return f"{100 * a / b:.{d}f}%" if b else "-"

    mods = [(m, module_progress(m)) for m in config.all_modules()]
    have = [p for _m, p in mods if p]
    tot = {k: sum(p[k] for p in have) for k in have[0] if k != "libs"} if have else None
    lines = ["# Progress", "",
             "Generated by `python tools/c5d.py status`. Do not edit by hand.", ""]
    if tot:
        lines += [f"- **Matched:** {tot['matched']:,} / {tot['functions']:,} in-scope functions "
                  f"({pct(tot['matched'], tot['functions'], 2)})",
                  f"- **Bytes:** {tot['matched_bytes']:,} / {tot['bytes']:,} "
                  f"({pct(tot['matched_bytes'], tot['bytes'], 3)})", ""]
    lines += ["| Module | Binary | Matched | Bytes | Attempted, not matched | Flagged for review |",
              "|---|---|---|---|---|---|"]
    for m, p in mods:
        if p is None:
            lines.append(f"| {m.id} | `{m.file}` | (no scope yet: `c5d --module {m.id} scope`) | | | |")
            continue
        lines.append(f"| {m.id} | `{m.file}` | {p['matched']:,} / {p['functions']:,} "
                     f"({pct(p['matched'], p['functions'], 2)}) | {p['matched_bytes']:,} / {p['bytes']:,} "
                     f"({pct(p['matched_bytes'], p['bytes'], 3)}) | {p['open']} | {p['review']} |")
    legacy = []                         # view-only builds: listed, not counted in the totals
    for m, _p in mods:
        for b in m.legacy_builds:
            lm = config.Module(m.id, json.loads(config.SHARED.read_text())["modules"][m.id], b)
            lp = module_progress(lm)
            if lp:
                legacy.append(f"| {m.id} ({b}, view-only) | `{m.file}` | {lp['matched']:,} / {lp['functions']:,} "
                              f"({pct(lp['matched'], lp['functions'], 2)}) | {lp['matched_bytes']:,} / "
                              f"{lp['bytes']:,} ({pct(lp['matched_bytes'], lp['bytes'], 3)}) | | |")
    lines += legacy
    libs = [(m, name, l) for m, p in mods if p for name, l in p["libs"].items()]
    if libs:
        lines += ["", "Statically linked libraries, built from their own unaltered source (`c5d lib`, "
                  "docs/openssl-rebuild.md). Not in the totals above.", "",
                  "| Module | Library | Matched | Bytes |", "|---|---|---|---|"]
        for m, name, l in libs:
            lines.append(f"| {m.id} | {name} {l['version']} | {l['matched']:,} / {l['functions']:,} "
                         f"({pct(l['matched'], l['functions'], 2)}) | {l['matched_bytes']:,} / {l['bytes']:,} "
                         f"({pct(l['matched_bytes'], l['bytes'], 3)}) |")
    if tot and tot["review"]:
        lines += ["", "Flagged for review: fake matches, marked `// c5d-review:` in the source (see README)."]
    if tot and tot["attempts"]:
        lines += ["", f"Agent attempts logged locally: {tot['attempts']}, {tot['attempts_ok']} matched "
                      f"({pct(tot['attempts_ok'], tot['attempts'], 0)})."]
    lines += ["", "Scope: see `python tools/c5d.py --module <id> scope` (library, linker and compiler "
              "generated code are excluded; so are SQLite in db and ICU in loc).", ""]
    (ROOT / "PROGRESS.md").write_text("\n".join(lines), encoding="utf-8")
    print("\n".join(lines))
    return 0


def cmd_remote(args):
    """Talk to the coordination server: login, claim, report, release, status."""
    import remote
    if args.action == "login":
        if not (args.server and args.token):
            sys.exit("usage: c5d remote login --server URL --token TOKEN")
        r = remote.Remote(args.server, args.token)
        me = r.call("GET", "/api/me")
        loc = remote.load_local()
        loc.update({"server": r.server, "token": r.token})
        remote.save_local(loc)
        print(f"logged in to {r.server} as {me['login']} (saved to config.local.json)")
        return 0
    r = remote.Remote()
    if args.action == "status":
        me = r.call("GET", "/api/me")
        print(f"{me['login']}  terms accepted: {me['accepted_terms']}  claims: {len(me['claims'])}")
        for c in me["claims"]:
            mid = c.get("module", config.DEFAULT_MODULE)
            print(f"  {mid + ':':<5}0x{c['addr']:08x}  {c['worker']:<6} {c['size']:>6}b  {c['name']}")
        return 0
    if args.action == "claim":
        body = {"n": args.n, "worker_prefix": args.worker_prefix, "min_size": args.min_size,
                "model": claim_model(args)}
        if args.max_size:
            body["max_size"] = args.max_size
        if args.addr:
            if len(args.addr) > 1:
                sys.exit("claim takes at most one address")
            body["addr"] = f"0x{addr_arg(args.addr[0]):08x}"
        if M.format == "macho":
            for c in reserve_remote(r, body):
                print(f"{M.id}:{c['addr']} reserved for {c['worker']}")
        else:
            remote_claim(r, body)
        return 0
    if args.action == "report":
        if args.claimed:
            if args.addr:
                sys.exit("give addresses or --claimed, not both")
            mine = r.call("GET", "/api/me")["claims"]
            addrs = [c["addr"] for c in mine if c.get("module", config.DEFAULT_MODULE) == M.id]
            others = sorted({c.get("module", config.DEFAULT_MODULE) for c in mine} - {M.id})
            if others:
                print(f"note: also holding claims in {', '.join(others)}; report those with "
                      f"--module <id> --claimed")
            if not addrs:
                print(f"no {M.id} claims to report")
                return 0
        elif args.addr:
            addrs = [addr_arg(x) for x in args.addr]
        else:
            sys.exit("usage: c5d remote report <addr> [<addr> ...] | --claimed")
        if len(addrs) > 1 and any(v is not None for v in (args.tokens_in, args.tokens_out,
                                                          args.tokens_cached)):
            sys.exit("--tokens-* are per function; report one address at a time with them")
        remote_report(r, addrs, args.model, args.tokens_in, args.tokens_out,
                      args.tokens_cached, args.tries, only_match=args.claimed)
        return 0
    if args.action == "release":
        if not args.addr:
            sys.exit("usage: c5d remote release <addr> [<addr> ...]")
        for x in args.addr:
            a = addr_arg(x)
            r.call("POST", "/api/release", {"addr": f"0x{a:08x}"})
            release(a)
            print(f"{fn_label(a)}: released")
        return 0


def cmd_exports(_args):
    """modules/<id>/symbols/exports.txt from the binary's export table. A DLL exports its
    classes under their decorated C++ names, which is exactly what the symbol map needs, so
    every exported function starts out named and its callers can link against it."""
    from binfmt import PEImage
    img = PEImage(GAME_EXE)
    exports = img.exports()                 # {name: va}
    rows = sorted((va, name) for name, va in exports.items()
                  if name.startswith("?") or name.startswith("_") or name.isidentifier())
    out = M.symbols_dir / "exports.txt"
    out.parent.mkdir(parents=True, exist_ok=True)
    lines = [f"# {M.file} export table (written by `c5d exports`; don't edit by hand)\n"]
    lines += [f"0x{va:08x} {name}\n" for va, name in rows]
    out.write_text("".join(lines), encoding="utf-8")
    print(f"wrote {len(rows)} exported names to {M.rel(out)}")
    return 0


def cmd_scope(_args):
    if M.format == "macho":
        import mac_scope
        return mac_scope.run(GAME_EXE, CFG["modules"]["mac"]["sha256"], M.scope_overrides, BUILD / "inventory")
    import scope
    scope.run(LinkCtx(), M.root, BUILD, GAME_EXE)
    return 0


def cmd_boundaries(args):
    """Find functions Ghidra split in two, or misread so that entries sit inside another
    function; --write adds them to boundary_overrides.txt."""
    import boundaries
    from binfmt import PEImage
    rows = config.load_functions()          # already-fixed ones aren't reported again
    img, protected = PEImage(GAME_EXE), set(load_symbols().values())
    found = [(e, x, ab, True, "tail " + ", ".join(f"0x{a:08x}" for a in ab)
              + " reached only by jumps from inside")
             for e, x, ab in boundaries.find_splits(img, rows, protected=protected)]
    done = {a for f in found for a in f[2]}
    for e, x, ab, listed in boundaries.find_misplaced(img, rows, protected=protected):
        ab = [a for a in ab if a not in done]
        if ab:
            found.append((e, x, ab, listed, ("" if listed else "start not listed; ")
                          + "entries inside it: " + ", ".join(f"0x{a:08x}" for a in ab)))
    done |= {a for f in found for a in f[2]} | {f[0] for f in found}
    for e, x, ab, imp in boundaries.find_truncated(img, rows, protected=protected):
        if e not in done and not done & set(ab):
            found.append((e, x, ab, True, f"cut short at a call to {imp}, which returns"
                          + ("; absorbs " + ", ".join(f"0x{a:08x}" for a in ab) if ab else "")))
    done |= {f[0] for f in found}
    for e, x, callee in boundaries.find_padded(img, rows):
        if e not in done:
            found.append((e, x, [], True, f"ends in a call to {callee}, which doesn't return; "
                          "the listed range took the int3 padding after it"))
    for entry, end, absorbed, listed, why in found:
        print(f"  0x{entry:08x} 0x{end:08x}{'' if listed else ' new'}  {why}")
    print(f"{len(found)} function(s) with wrong boundaries found")
    if args.write and found:
        path = config.boundary_overrides_path()
        text = path.read_text(encoding="utf-8") if path.exists() else ""
        lines = [f"0x{e:08x} 0x{x:08x}{'' if listed else ' new'}  # auto (c5d boundaries): {why}\n"
                 for e, x, ab, listed, why in found]
        sep = "\n" if text and not text.endswith("\n") else ""
        path.write_text(text + sep + "".join(lines), encoding="utf-8")
        print(f"appended {len(found)} line(s) to {path.name}; now run `c5d scope`, `c5d queue` "
              "and `c5d fingerprint`")
    return 0


class LinkCtx:
    """Tool paths and flags for the LTCG build."""

    def __init__(self, extra_flags=()):
        vc = Path(CFG["msvc_bin"]).parent
        self.cl = MSVC_CL
        self.lib = vc / "bin" / "lib.exe"
        self.link = vc / "bin" / "link.exe"
        self.ml = vc / "bin" / "ml.exe"
        self.cflags = [f for f in CFG["cflags"] if f != "/c"] + ["/c", *extra_flags]
        self.env = msvc_env()
        self.libpaths = [vc / "lib", winsdk_dir() / "Lib"]
        self.build = work_dir()
        self.root = ROOT
        self.objcache = OBJ_CACHE
        self.tool = config.tool_cmd          # [exe] on Windows, [wine, Z:\\...] elsewhere
        self.wp = config.winpath

    def flags_for(self, src):
        return flags_for(src, self.cflags)

    def gl_flags(self, src):
        return ["/GL"] if uses_gl(src) else []

    def pch(self, src, flags):
        """(flags, PCH object or None) for a file with a `// c5d-pch:` line (tools/pch.py)."""
        return pch_apply(src, flags)


def cmd_build(args):
    """Hybrid exe: our code relocated into a copy of the game exe (tools/hybrid.py)."""
    import csv
    import hybrid
    import ltcg
    from binfmt import PEImage
    state = BUILD / "hybrid"
    if args.clean:
        if M.id != config.DEFAULT_MODULE:
            return hybrid.clean_dll(CFG["game_dir"], M.file, state, M.build_hash)
        rc = hybrid.clean_game(CFG["game_dir"], CFG["target_exe"], state)
        # the exe's clean leaves the install as shipped: put back DLLs a module run swapped in
        for other in config.all_modules():
            other_state = other.build / "hybrid"
            if other.id != M.id and hybrid.has_dll_backup(other_state, other.file):
                print(f"{other.id}: ", end="")
                rc = hybrid.clean_dll(CFG["game_dir"], other.file, other_state, other.build_hash) or rc
        return rc
    load_func_sizes()
    syms = load_symbols()
    image = PEImage(GAME_EXE)
    sources = default_sources()
    per_file = compile_all(sources, ())
    # libraries built from their own source (c5d lib) go in as they are, after the game code
    from binfmt import CoffObject
    libs = {src: obj_path for src, _co, obj_path in library_objects()}
    per_file += [(src, CoffObject(o)) for src, o in libs.items()]
    test_img, lmap = ltcg_link(image, syms, sources, per_file, (), list(libs.values()))
    convs = {}
    if (BUILD / "queue.csv").exists():
        with open(BUILD / "queue.csv", newline="") as fh:
            convs = {int(r["entry"], 16): r["conv"] for r in csv.DictReader(fh)}
    items = []
    lib_local = {}
    for src, obj in per_file:
        prefer, local = _lib_context(libs, src, lib_local)
        lmap.by_name.prefer, lmap.local = prefer, local
        for sym, sec, start, end in obj.functions():
            va = local.get(sym.name, syms.get(sym.name))
            if va is None:
                continue
            size = FUNC_SIZES.get(va, end - start)
            refs = obj_refs_of(sec, start, end)
            res = ltcg.compare(sym.name, image, va, size, test_img, lmap, syms, refs)
            items.append(hybrid.Item(sym.name, va, size, res, refs, convs.get(va, ""), str(src),
                                     prefer, local))
    r = hybrid.build(GAME_EXE, image, test_img, lmap, syms, items, state / CFG["target_exe"],
                     diff=args.diff, force=args.force)
    text = hybrid.report(r, ROOT)
    (state / "report.txt").write_text(text + "\n", encoding="utf-8")
    print(text)
    if r["errors"] or (not r["patched"] and not r["identical"]):
        return 1
    if args.run:
        if M.id != config.DEFAULT_MODULE:
            exe = config.module(config.DEFAULT_MODULE).file
            hybrid.run_with_dll(r["out"], CFG["game_dir"], M.file, exe, state, M.build_hash,
                                patched=bool(r["patched"]))
        else:
            hybrid.run_in_game(r["out"], CFG["game_dir"], state)
    return 0


def cmd_setup(args):
    import setup_env
    return setup_env.run(args)


def cmd_lib(args):
    """Statically linked libraries rebuilt from their own source (tools/libbuild.py)."""
    import libbuild
    return libbuild.cmd_lib(args, M, CFG, GAME_EXE)


# commands that need the game exe and the toolchain from `c5d setup`
NEEDS_SETUP = {"env", "analyze", "dump", "match", "scope", "queue", "task", "agent", "build",
               "fingerprint", "classes", "lib"}


# what a legacy build (--build 2014) can do: it's view-only, checked in fingerprint mode
LEGACY_OK = {"match", "status"}


def require_setup(cmd, args=None):
    if M.legacy:
        if cmd not in LEGACY_OK:
            sys.exit(f"the {M.legacy} build is view-only: `{cmd}` works on the current build "
                     f"({M.build_label or 'see config.json'}); drop --build")
        if cmd == "match":
            args.fingerprints = True        # its exe isn't on anyone's disk any more
    if cmd not in NEEDS_SETUP:
        return
    if M.format == "macho":
        if cmd in ("scope", "match", "fingerprint"):
            return
        sys.exit(f"`{cmd}` does not yet support the Mac executable. "
                 "Use `c5d --module mac setup` to verify it.")
    if cmd == "match" and fingerprint_mode(args):
        if not CFG.get("msvc_bin"):
            sys.exit("msvc_bin not set: run `python tools/c5d.py setup` (or set it in config.local.json)")
        return                              # fingerprint mode needs only the compiler
    missing = config.missing_machine_keys(CFG)
    if missing:
        sys.exit(f"not set up yet ({', '.join(missing)} missing): run `python tools/c5d.py setup`")
    if cmd != "env":
        import setup_env
        if not setup_env.exe_is_target(GAME_EXE, CFG["target_build_hash"]):
            sys.exit(f"{GAME_EXE} is missing or is not the build this project targets "
                     f"({CFG.get('target_build', '')}); run `python tools/c5d.py setup`")


def main():
    p = argparse.ArgumentParser(prog="c5d")
    p.add_argument("--worker", default=None,
                   help="worker id: isolated build dir (build/<module>/work/<id>) so workers can run in parallel")
    p.add_argument("--module", default=None, choices=[m.id for m in config.all_modules()],
                   help="which binary to work on (default: exe, or the module of a qualified "
                        "address such as db:0x10001000). Its files are in modules/<id>/")
    p.add_argument("--build", default=None,
                   help="a legacy build of the module, e.g. 2014 for the exe: view-only, only "
                        "`match` (fingerprint mode) and `status` work on it")
    sub = p.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("setup", help="verify the Mac game on macOS or set up the Windows toolchain")
    s.add_argument("--game", help="install folder containing the game executable or Civilization V.app "
                                  "(default: search Steam libraries)")
    s.add_argument("--ghidra", help="Ghidra install folder (default: search common places)")
    s.add_argument("--msvc", help="folder containing the VC++ 2008 cl.exe (default: search common places)")
    s.add_argument("--vc8", help="optional: folder containing the VS2005 SP1 cl.exe (14.00.50727.762), "
                   "for libraries built with it (c5d lib)")
    s.add_argument("--no-install", action="store_true", help="don't pip-install missing Python packages")
    s.add_argument("--sdk-headers", action="store_true", help="also fetch the Civ V SDK headers (git)")
    s.add_argument("--skip-test", action="store_true", help="skip the test match at the end")
    s.set_defaults(fn=cmd_setup)
    b = sub.add_parser("build", help="hybrid exe: rebuild matched functions from source into a copy "
                       "of the game exe and verify it (see README)")
    b.add_argument("--diff", action="store_true",
                   help="also patch in non-matching functions whose references all check out (experimental)")
    b.add_argument("--force", action="store_true",
                   help="with --diff: allow custom LTCG calling conventions too (may crash)")
    b.add_argument("--run", action="store_true", help="copy the hybrid exe into the game folder and start it")
    b.add_argument("--clean", action="store_true", help="remove what --run put in the game folder")
    b.set_defaults(fn=cmd_build)
    sub.add_parser("env", help="check the toolchain").set_defaults(fn=cmd_env)
    a = sub.add_parser("analyze", help="Ghidra headless analysis + function export")
    a.add_argument("--reimport", action="store_true",
                   help="re-import and re-analyze even if the project exists")
    a.set_defaults(fn=cmd_analyze)
    d = sub.add_parser("dump", help="dump disassembly + decompile for addresses to build/dump")
    d.add_argument("addrs", nargs="+", help="function entry addresses, e.g. 0x00813940 or db:0x10001000")
    d.set_defaults(fn=cmd_dump)
    m = sub.add_parser("match", help="compile sources and compare against the original exe")
    m.add_argument("sources", nargs="*", help=".cpp files (default: all of src/)")
    m.add_argument("--only", action="append", help="only functions whose name contains this")
    m.add_argument("--all-files", action="store_true",
                   help="with --addr: build all of src/, not just the files connected to it")
    m.add_argument("--addr", action="append", type=addr_arg,
                   help="only the function at this address, e.g. 0x00401000 or db:0x10001000 (repeatable)")
    m.add_argument("--flag", action="append", help="extra cl.exe flag for this run (repeatable)")
    m.add_argument("-v", "--verbose", action="store_true", help="always show disassembly and relocations")
    m.add_argument("--obj", action="store_true",
                   help="fast per-file mode (no /GL + /LTCG link); fine for simple leaf functions")
    m.add_argument("--around", action="append", metavar="PATH",
                   help="build only the files connected to this source (repeatable) and "
                        "compare every function in them; CI uses it for pull requests")
    m.add_argument("--around-from", metavar="FILE",
                   help="like --around, for each path listed in FILE (one per line)")
    m.add_argument("--status-out", metavar="FILE",
                   help="also write the results as a status CSV here (works with --around, "
                        "which leaves progress/status.csv alone)")
    m.add_argument("--no-libs", action="store_true",
                   help="leave out libraries built from their own source (c5d lib)")
    m.add_argument("--fingerprints", action="store_true",
                   help="check against data/fingerprints.csv instead of the exe "
                        "(automatic when the exe isn't there, e.g. in CI)")
    m.set_defaults(fn=cmd_match)
    sub.add_parser("fingerprint", help="write data/fingerprints.csv from the exe (maintainers)"
                   ).set_defaults(fn=cmd_fingerprint)
    sub.add_parser("scope", help="classify functions: game (in scope) vs library/generated"
                   ).set_defaults(fn=cmd_scope)
    bd = sub.add_parser("boundaries", help="find functions Ghidra split in two or misread "
                        "(see boundary_overrides.txt)")
    bd.add_argument("--write", action="store_true", help="append what's found to boundary_overrides.txt")
    bd.set_defaults(fn=cmd_boundaries)
    q = sub.add_parser("queue", help="build the leaves-first work queue (build/queue.csv)")
    q.add_argument("--top", type=int, default=20)
    q.set_defaults(fn=cmd_queue)
    cl = sub.add_parser("classes", help="classes found from vtables: most unmatched members first, "
                        "or `classes 0x<addr>` for one class")
    cl.add_argument("addr", nargs="?", help="a vtable or member function address")
    cl.add_argument("--top", type=int, default=30)
    cl.set_defaults(fn=cmd_classes)
    t = sub.add_parser("task", help="task bundles: `next` writes them, `check <addr>` verifies one")
    t.add_argument("action", choices=["next", "check", "release"])
    t.add_argument("addr", nargs="?")
    t.add_argument("--n", type=int, default=5)
    t.add_argument("--tries", type=int, default=3)
    t.add_argument("--min-size", type=int, default=5)
    t.add_argument("--max-size", type=int, default=None)
    t.add_argument("--order", choices=["size", "family"], default="size",
                   help="family: functions most like matched code first (size filters still apply)")
    t.add_argument("--worker-prefix", default=None,
                   help="claim each task for its own worker id (<prefix>1, <prefix>2, ...)")
    t.add_argument("--local", action="store_true",
                   help="claim only on this machine (no login needed; others can be handed the same "
                        "functions, so only for work nobody else will pick up)")
    t.add_argument("--model", default=None,
                   help="next: model/tool that will write them, recorded on the server claim "
                        "(default: \"model\" in config.local.json)")
    t.add_argument("-v", "--verbose", action="store_true")
    t.set_defaults(fn=cmd_task)
    ag = sub.add_parser("agent", help="run agent_cmd (config.local.json) over the next N tasks")
    ag.add_argument("--n", type=int, default=5)
    ag.add_argument("--tries", type=int, default=3)
    ag.add_argument("--min-size", type=int, default=5)
    ag.add_argument("--max-size", type=int, default=None)
    ag.add_argument("--timeout", type=int, default=1800)
    ag.add_argument("--model", default=None,
                    help="recorded on the server claims (default: \"model\" in config.local.json)")
    ag.add_argument("--remote", action="store_true",
                    help="claim from the server and report each result (with token usage)")
    ag.add_argument("--local", action="store_true",
                    help="without --remote: claim only on this machine (see `task --local`)")
    ag.set_defaults(fn=cmd_agent)
    sub.add_parser("status", help="write PROGRESS.md").set_defaults(fn=cmd_status)
    lb = sub.add_parser("lib", help="statically linked libraries built from their own source: "
                        "`lib build <name>`, `lib identify <name>` (see docs/openssl-rebuild.md)")
    lb.add_argument("action", choices=["build", "identify"])
    lb.add_argument("name", help="a library in modules/<id>/libs/, e.g. openssl")
    lb.add_argument("--force", action="store_true", help="build: recompile even if nothing changed")
    lb.add_argument("--build-first", action="store_true", help="identify: run `lib build` first")
    lb.set_defaults(fn=cmd_lib)
    ex = sub.add_parser("exports", help="write the module's exported names to "
                        "modules/<id>/symbols/exports.txt (DLLs export their C++ classes)")
    ex.set_defaults(fn=cmd_exports)
    rm = sub.add_parser("remote", help="coordination server: login | status | claim | report | release")
    rm.add_argument("action", choices=["login", "status", "claim", "report", "release"])
    rm.add_argument("addr", nargs="*",
                    help="report and release take several (report re-checks them in one build)")
    rm.add_argument("--claimed", action="store_true",
                    help="report: every function you hold a claim on; reports MATCHes only and "
                         "leaves the rest claimed")
    rm.add_argument("--server")
    rm.add_argument("--token")
    rm.add_argument("--n", type=int, default=1)
    rm.add_argument("--worker-prefix", default="w")
    rm.add_argument("--min-size", type=int, default=0)
    rm.add_argument("--max-size", type=int, default=None)
    rm.add_argument("--model", default=None,
                    help="model/tool that wrote it; claim records it too (default: \"model\" in "
                         "config.local.json, then the claim's)")
    rm.add_argument("--tokens-in", type=int, default=None,
                    help="default: what `c5d agent` recorded for this task (build/tasks/<addr>/usage.json)")
    rm.add_argument("--tokens-out", type=int, default=None)
    rm.add_argument("--tokens-cached", type=int, default=None)
    rm.add_argument("--tries", type=int, default=None, help="matcher iterations used")
    rm.set_defaults(fn=cmd_remote)
    args = p.parse_args()
    global WORKER
    WORKER = args.worker
    require_setup(args.cmd, args)
    sys.exit(args.fn(args))


if __name__ == "__main__":
    os.chdir(ROOT)
    main()
