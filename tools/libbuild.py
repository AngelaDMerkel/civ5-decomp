"""Statically linked libraries rebuilt from their own source (c5d lib ...).

Some of a binary's code is a third-party library the game linked in, built by its own
makefile with its own compiler. That code isn't hand-written here: the library's official
source is kept unaltered in third_party/, built the way its vendor's build does it, and
compared against the binary. See docs/openssl-rebuild.md.

    python tools/c5d.py lib build openssl      compile the library (build/<module>/libs/<name>/)
    python tools/c5d.py lib identify openssl   name the binary's functions from that build and
                                               write modules/<module>/symbols/libs/<name>.txt

A library is described by modules/<module>/libs/<name>/lib.json:

    name, version        what it is
    upstream             {"url", "sha256"} of the official archive the source came from
    source               the unaltered source folder (third_party/...), with UPSTREAM.json
    compiler             a key of config.json "compilers" (its cl.exe is config.local.json
                         "<compiler>_bin", set by `c5d setup --<compiler>`)
    cflags               the vendor makefile's flags, as given
    copy                 {"dest": "from"}: headers the makefile copies before compiling
                         (paths relative to the source folder)
    files                the .c files to compile, relative to the source folder
    range                ["0x<start>", "0x<end>"): where the library sits in the binary

Each file is compiled with the source folder's copy (under build/) as the working
directory and a relative `.\\dir\\file.c` path, as the vendor makefile does, because
__FILE__ strings end up in the binary.
"""
import hashlib
import json
import os
import shutil
import struct
import subprocess
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import config
from binfmt import CoffObject, PEImage

REL32 = 0x14          # IMAGE_REL_I386_REL32
DIR32 = 0x06          # IMAGE_REL_I386_DIR32


# ---------------------------------------------------------------- spec

class Library:
    def __init__(self, module, name):
        self.module = module
        self.dir = module.root / "libs" / name
        spec_path = self.dir / "lib.json"
        if not spec_path.exists():
            raise SystemExit(f"no library {name!r}: {module.rel(spec_path)} doesn't exist")
        self.spec = json.loads(spec_path.read_text())
        self.name = self.spec["name"]
        self.source = config.ROOT / self.spec["source"]
        self.lo, self.hi = (int(x, 16) for x in self.spec["range"])
        self.out = module.build / "libs" / self.name
        self.tree = self.out / "tree"
        self.objdir = self.out / "obj"
        self.symbols_txt = module.symbols_dir / "libs" / f"{self.name}.txt"

    def obj_of(self, src):
        return self.objdir / (Path(src).stem + ".obj")


def compiler_bin(cfg, key):
    """The bin folder of compiler `key` from config.local.json, or exit with how to set it."""
    comp = cfg.get("compilers", {}).get(key)
    if not comp:
        raise SystemExit(f"compiler {key!r} isn't in config.json \"compilers\"")
    b = cfg.get(comp["local_key"])
    if not b:
        raise SystemExit(f"{comp['local_key']} not set: run `python tools/c5d.py setup --{key} "
                         f"<folder with its cl.exe>` (needs cl {comp['version']}; see docs/openssl-rebuild.md)")
    return Path(b), comp


def compiler_env(bin_dir, comp, cfg):
    """PATH and INCLUDE for a compiler: its own CRT headers, then the Windows SDK headers
    the project's compiler uses (they declare, they don't generate code)."""
    env = dict(os.environ)
    env["PATH"] = str(bin_dir) + os.pathsep + env.get("PATH", "")
    inc = [Path(bin_dir).parent / comp.get("include", "INCLUDE")]
    sdk = Path(cfg["winsdk_dir"]) if cfg.get("winsdk_dir") else Path(cfg["msvc_bin"]).parent.parent / "WinSDK"
    inc.append(sdk / "Include")
    env["INCLUDE"] = ";".join(config.winpath(p) for p in inc)
    return config.tool_env(env)


# ---------------------------------------------------------------- build

def _tree_digest(lib, banner):
    """Everything that decides the objects: compiler banner, spec, every vendored file."""
    h = hashlib.sha256()
    h.update(banner.encode() + b"\0")
    h.update(json.dumps(lib.spec, sort_keys=True).encode() + b"\0")
    for p in sorted(lib.source.rglob("*")):
        if p.is_file():
            h.update(p.relative_to(lib.source).as_posix().encode() + b"\0" + p.read_bytes())
    return h.hexdigest()


def _banner(bin_dir, env):
    r = subprocess.run(config.tool_cmd(Path(bin_dir) / "cl.exe"), capture_output=True, text=True, env=env)
    return ((r.stderr or r.stdout).strip().splitlines() or ["?"])[0]


def build(module, cfg, name, force=False):
    """Compile library `name`. Returns (lib, [obj paths]). Rebuilds only when the compiler,
    the spec or a vendored file changed."""
    lib = Library(module, name)
    bin_dir, comp = compiler_bin(cfg, lib.spec["compiler"])
    env = compiler_env(bin_dir, comp, cfg)
    banner = _banner(bin_dir, env)
    if f"Version {comp['version']} " not in banner:
        raise SystemExit(f"{bin_dir}: expected cl {comp['version']}, got: {banner}")
    digest = _tree_digest(lib, banner)
    stamp = lib.out / "built.sha256"
    objs = [lib.obj_of(f) for f in lib.spec["files"]]
    if not force and stamp.exists() and stamp.read_text().strip() == digest and all(o.exists() for o in objs):
        print(f"{lib.name}: up to date ({len(objs)} objects in {module.rel(lib.objdir)})")
        return lib, objs
    if lib.tree.exists():
        shutil.rmtree(lib.tree)
    shutil.copytree(lib.source, lib.tree)
    for dest, src in lib.spec.get("copy", {}).items():
        (lib.tree / dest).parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(lib.source / src, lib.tree / dest)
    if lib.objdir.exists():
        shutil.rmtree(lib.objdir)
    lib.objdir.mkdir(parents=True)
    cl = config.tool_cmd(Path(bin_dir) / "cl.exe")

    def one(src):
        rel = "." + "\\" + src.replace("/", "\\")
        cmd = [*cl, *lib.spec["cflags"], "/c", f"/Fo{config.winpath(lib.obj_of(src))}", rel]
        r = subprocess.run(cmd, cwd=lib.tree, capture_output=True, text=True, env=env)
        return src, r.returncode, (r.stdout + r.stderr).strip()

    with ThreadPoolExecutor(max_workers=os.cpu_count() or 1) as pool:
        results = list(pool.map(one, lib.spec["files"]))
    failed = [(s, out) for s, rc, out in results if rc]
    if failed:
        for s, out in failed[:5]:
            print(f"FAIL {s}\n{out[-800:]}")
        raise SystemExit(f"{lib.name}: {len(failed)} of {len(results)} files failed to compile")
    stamp.write_text(digest + "\n")
    print(f"{lib.name}: built {len(objs)} objects with {banner.split('Compiler ')[-1]} "
          f"into {module.rel(lib.objdir)}")
    return lib, objs


# ---------------------------------------------------------------- identify

class LibFunction:
    """One function of the library build: its code (switch tables included) and which
    bytes relocations fill in."""
    __slots__ = ("obj", "index", "name", "code", "mask", "relocs", "static")

    def __init__(self, obj, index, sym, sec, start, end):
        self.obj, self.index, self.name = obj, index, sym.name
        self.static = sym.storage == 3
        self.code = sec.data[start:end]
        mask = bytearray(end - start)
        self.relocs = []
        for r in sec.relocs:
            if start <= r.offset < end:
                o = r.offset - start
                for k in range(4):
                    if o + k < len(mask):
                        mask[o + k] = 1
                self.relocs.append((o, r.type, r.symbol))
        self.mask = bytes(mask)

    @property
    def key(self):
        return (self.obj, self.name)

    def fits(self, image, va):
        b = image.read(va, len(self.code))
        return len(b) == len(self.code) and all(m or x == y for x, y, m in zip(self.code, b, self.mask))


def library_functions(objs, coffs=None):
    """Every function of the build's objects, in object then section order. `coffs`, if a
    dict, gets each object's CoffObject by name (for data_fits)."""
    out = []
    for obj in objs:
        co = CoffObject(obj)
        if coffs is not None:
            coffs[Path(obj).stem] = co
        for i, (sym, sec, start, end) in enumerate(sorted(co.functions(), key=lambda t: (t[1].index, t[2]))):
            out.append(LibFunction(Path(obj).stem, i, sym, sec, start, end))
    return out


def _data_blob(co, sym):
    """(bytes, mask) of a data symbol defined in `co`: from it to the next symbol in its
    section (or the section's end), relocated bytes masked. None if it isn't plain data."""
    if sym.section <= 0 or sym.is_function or sym.section not in co.sections:
        return None
    sec = co.sections[sym.section]
    if not sec.data:
        return None                                   # .bss: nothing to compare
    after = [s.value for s in co.symbols.values() if s.section == sym.section and s.value > sym.value]
    end = min(after) if after else len(sec.data)
    data = sec.data[sym.value:end]
    mask = bytearray(len(data))
    for r in sec.relocs:
        if sym.value <= r.offset < end:
            for k in range(4):
                if r.offset - sym.value + k < len(mask):
                    mask[r.offset - sym.value + k] = 1
    return data, bytes(mask)


def data_fits(image, f, va, co):
    """True unless a data object `f` refers to (a table, a string) has different bytes in
    the binary at the address `f`'s reference there points to. Byte-identical functions
    (`return &table;`, the same code over another algorithm's constants) differ only in
    what they point at, so this tells them apart."""
    for off, rtype, sym in f.relocs:
        blob = _data_blob(co, sym)
        if not blob or len(blob[0]) < 4:
            continue
        t = _target(image, va, off, rtype, f.code)
        if t is None:
            continue
        try:
            b = image.read(t, len(blob[0]))
        except ValueError:
            return False
        if len(b) != len(blob[0]) or any(not m and x != y for x, y, m in zip(blob[0], b, blob[1])):
            return False
    return True


def _target(image, va, off, rtype, code):
    """Where a relocated field in the binary points (None if it's not a code/data address)."""
    field = struct.unpack_from("<i", image.read(va + off, 4))[0]
    addend = struct.unpack_from("<i", code, off)[0]
    if rtype == REL32:
        return (va + off + 4 + field - addend) & 0xFFFFFFFF
    if rtype == DIR32:
        return (field - addend) & 0xFFFFFFFF
    return None


def library_entries(module, lib):
    """The binary's functions that belong to the library: in its range and put in its
    category by scope.csv (scope_overrides.txt). Without a scope.csv, the whole range,
    minus what can't be library code (import stubs, thunks, the CRT)."""
    rows = [r for r in config.load_functions() if lib.lo <= int(r["entry"], 16) < lib.hi]
    scope = module.build / "scope.csv"
    if scope.exists():
        import csv
        with open(scope, newline="") as fh:
            cat = {int(r["entry"], 16): r["category"] for r in csv.DictReader(fh)}
        return sorted(int(r["entry"], 16) for r in rows if cat.get(int(r["entry"], 16)) == lib.name)
    return sorted(int(r["entry"], 16) for r in rows if r.get("thunk") != "1" and r.get("external") != "1")


def identify(module, cfg, name, image_path):
    """Name each function in the library's range from the build. Returns a report dict and
    writes the symbol file."""
    lib = Library(module, name)
    objs = [lib.obj_of(f) for f in lib.spec["files"]]
    missing = [o for o in objs if not o.exists()]
    if missing:
        raise SystemExit(f"{lib.name}: not built yet ({len(missing)} objects missing): run `c5d lib build {name}`")
    image = PEImage(image_path)
    coffs = {}
    funcs = library_functions(objs, coffs)
    by_head = defaultdict(list)
    for f in funcs:
        by_head[f.code[:4] if len(f.code) >= 4 and not any(f.mask[:4]) else None].append(f)
    entries = library_entries(module, lib)

    # 1. bytes: every build function that fits at each entry; where several do, the ones
    #    whose referenced data also matches
    cands = {}
    for a in entries:
        head = image.read(a, 4)
        c = [f for f in by_head.get(head, []) + by_head[None] if f.fits(image, a)]
        if len({f.key for f in c}) > 1:
            c = [f for f in c if data_fits(image, f, a, coffs[f.obj])] or c
        cands[a] = c
    named = {a: c[0] for a, c in cands.items() if len({f.key for f in c}) == 1}

    def by_name(f_name, obj):
        """The assigned address of a symbol seen from `obj` (statics are per object)."""
        return addr_of.get((obj, f_name)) or addr_of_ext.get(f_name)

    # 2. references: an identified function's relocation to a library function says which
    #    address that function has. Repeat until nothing new is learned.
    keyed = {f.key: f for f in funcs}
    ext = defaultdict(list)
    for f in funcs:
        if not f.static:
            ext[f.name].append(f)
    def calls_agree(f, a):
        """f's references to library functions already placed point where they are, and
        none lands on a function placed under another name."""
        for off, rtype, sym in f.relocs:
            want = by_name(sym.name, f.obj)
            got = _target(image, a, off, rtype, f.code)
            if want is not None and got != want:
                return False
            if want is None and got in named and named[got].name != sym.name:
                return False
        return True

    changed = True
    while changed:
        changed = False
        addr_of = {f.key: a for a, f in named.items()}
        addr_of_ext = {f.name: a for a, f in named.items() if not f.static}
        for a, f in list(named.items()):
            for off, rtype, sym in f.relocs:
                t = _target(image, a, off, rtype, f.code)
                if t is None or t not in cands or t in named:
                    continue
                want = keyed.get((f.obj, sym.name)) or (ext[sym.name][0] if len(ext[sym.name]) == 1 else None)
                if want and want in cands[t]:
                    named[t] = want
                    changed = True
        # ... and the other way: of byte-identical candidates, the one whose own calls
        # land on the right functions (BF_ vs CAST_ vs idea_ofb64_encrypt)
        taken = {f.key for f in named.values()}
        for a in entries:
            if a in named or len({f.key for f in cands[a]}) < 2:
                continue
            c = [f for f in cands[a] if f.key not in taken and calls_agree(f, a)]
            if len({f.key for f in c}) == 1:
                named[a] = c[0]
                taken.add(c[0].key)
                changed = True

    # 3. link order: the linker keeps each object's functions together, in their order
    order = sorted(named)
    for a in entries:
        if a in named or not cands[a]:
            continue
        prev = next((named[x] for x in reversed(order) if x < a), None)
        nxt = next((named[x] for x in order if x > a), None)
        pick = [f for f in cands[a]
                if (prev and f.obj == prev.obj and f.index > prev.index and
                    (not nxt or nxt.obj != f.obj or f.index < nxt.index))
                or (nxt and f.obj == nxt.obj and f.index < nxt.index and (not prev or prev.obj != f.obj))]
        if len({f.key for f in pick}) == 1:
            named[a] = pick[0]

    # 4. identical functions of one object (finish/clear_finish with the same body): the
    #    linker keeps the object's order, so the k addresses get its k functions in turn
    groups = defaultdict(list)
    taken = {f.key for f in named.values()}
    for a in entries:
        if a not in named and cands[a]:
            left = tuple(sorted({f.key for f in cands[a] if f.key not in taken}))
            groups[left].append(a)
    for keys, addrs in groups.items():
        if len(keys) == len(addrs) and len({k[0] for k in keys}) == 1:
            by_key = {f.key: f for a in addrs for f in cands[a]}
            for a, k in zip(sorted(addrs), sorted(keys, key=lambda k: by_key[k].index)):
                named[a] = by_key[k]

    # one name per address and one address per name (a name used twice is left out)
    seen = defaultdict(list)
    for a, f in named.items():
        seen[f.name].append(a)
    dup_names = {n for n, aa in seen.items() if len(aa) > 1}
    final = {a: f for a, f in named.items() if f.name not in dup_names}

    # check: every relocation to a named library function points at its address
    addr_of = {f.key: a for a, f in final.items()}
    addr_of_ext = {f.name: a for a, f in final.items() if not f.static}
    ok = bad = 0
    bad_list = []
    for a, f in final.items():
        for off, rtype, sym in f.relocs:
            want = by_name(sym.name, f.obj)
            if want is None:
                continue
            got = _target(image, a, off, rtype, f.code)
            if got == want:
                ok += 1
            else:
                bad += 1
                bad_list.append((a, f.name, sym.name, got, want))

    lib.symbols_txt.parent.mkdir(parents=True, exist_ok=True)
    lines = [f"# {lib.name} {lib.spec['version']}: functions named from the library build "
             f"(`c5d lib identify {name}`); generated, don't edit by hand",
             *[f"0x{a:08x} {final[a].name}" for a in sorted(final)]]
    lib.symbols_txt.write_text("\n".join(lines) + "\n")
    unmatched = [a for a in entries if not cands[a]]
    unnamed = [a for a in entries if cands[a] and a not in final]
    return {"entries": len(entries), "matched": len(entries) - len(unmatched), "named": len(final),
            "unmatched": unmatched, "unnamed": unnamed, "dup_names": sorted(dup_names),
            "refs_ok": ok, "refs_bad": bad_list, "symbols": module.rel(lib.symbols_txt)}


# ---------------------------------------------------------------- command

def cmd_lib(args, module, cfg, image_path):
    if args.action == "build":
        build(module, cfg, args.name, force=args.force)
        return 0
    if args.action == "identify":
        if args.build_first:
            build(module, cfg, args.name)
        r = identify(module, cfg, args.name, image_path)
        print(f"{args.name}: {r['matched']} of {r['entries']} functions in the range match the build; "
              f"{r['named']} named -> {r['symbols']}")
        print(f"  references between library functions: {r['refs_ok']} agree, {len(r['refs_bad'])} don't")
        for a, n, s, got, want in r["refs_bad"][:10]:
            print(f"    0x{a:08x} {n}: {s} -> 0x{got or 0:08x}, expected 0x{want:08x}")
        if r["unmatched"]:
            print(f"  no match in the build: {', '.join(f'0x{a:08x}' for a in r['unmatched'][:20])}")
        if r["unnamed"]:
            print(f"  matched but name ambiguous: {len(r['unnamed'])} "
                  f"({', '.join(f'0x{a:08x}' for a in r['unnamed'][:10])}{' ...' if len(r['unnamed']) > 10 else ''})")
        if r["dup_names"]:
            print(f"  names on more than one address (left out): {', '.join(r['dup_names'][:10])}")
        return 0 if not r["unmatched"] and not r["refs_bad"] else 1
    raise SystemExit(f"unknown action {args.action}")
