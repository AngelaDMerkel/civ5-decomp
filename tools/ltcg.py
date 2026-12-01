"""Link-time-code-generation (LTCG) matching.

The original exe was built with /GL + /LTCG, so the code for a function is
only final after linking: the linker may give internal functions custom
register calling conventions, inline across files, and so on.

This mode compiles every source with /GL (except files whose c5d-cflags line
has -/GL: much of the original was built without it, and those objects keep
their compile-time code), links them all together with /LTCG into a
throwaway DLL (missing functions/globals become generated placeholders), and
compares each function in that DLL with the original.
Call/jump targets and absolute addresses are resolved through the linker
map file and import tables and checked against symbols.txt.
"""
import bisect
import re
import subprocess
from pathlib import Path

from binfmt import PEImage

UNRESOLVED_RE = re.compile(r'unresolved external symbol (?:"[^"]*" \((\S+)\)|(\S+))')
MAP_RE = re.compile(r"^\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s+(?:f\s+)?(?:i\s+)?(\S*)")


class _Names(dict):
    """name -> address in the test link. A name that several objects define at different
    addresses (file statics: OpenSSL has a static `init` in every m_*.c) resolves to the
    copy in `prefer`, an object file name, when that's set (cmd_match sets it to the object
    whose functions it is comparing); otherwise to the first one in the map."""

    def __init__(self):
        super().__init__()
        self.copies = {}            # name -> {object file name: address}, for those names only
        self.prefer = None

    def get(self, name, default=None):
        if self.prefer and name in self.copies:
            va = self.copies[name].get(self.prefer)
            if va is not None:
                return va
        return super().get(name, default)


class LinkMap:
    """Parse a VC++ 2008 /MAP file (public and static symbols).

    Note: under LTCG the map omits file-static data, so lookups near such
    data can land on an unrelated symbol; callers should treat a lookup
    into a stub with a non-zero delta as unresolved.
    """

    def __init__(self, path):
        self.local = {}             # name -> original address, for the code being compared only
        self.by_name = _Names()
        self.obj_of = {}
        items = set()
        for line in Path(path).read_text(errors="replace").splitlines():
            m = MAP_RE.match(line)
            if m:
                name, va, obj = m.group(1), int(m.group(2), 16), m.group(3)
                self.by_name.setdefault(name, va)
                self.by_name.copies.setdefault(name, {}).setdefault(Path(obj).name.lower(), va)
                self.obj_of.setdefault(name, obj)
                items.add((va, name))
        self.by_name.copies = {n: c for n, c in self.by_name.copies.items() if len(set(c.values())) > 1}
        items = sorted(items)
        self._vas = [va for va, _ in items]
        self._names = [n for _, n in items]

    def lookup(self, va):
        """VA -> (name, delta) for the nearest symbol at or below va."""
        i = bisect.bisect_right(self._vas, va) - 1
        if i < 0:
            return None, 0
        return self._names[i], va - self._vas[i]

    def next_after(self, va):
        i = bisect.bisect_right(self._vas, va)
        return self._vas[i] if i < len(self._vas) else None


def build(ctx, sources, include_syms, extra_objs=(), syms=None):
    """Compile with /GL and link with /LTCG. Returns (dll_path, map_path). `extra_objs` are
    linked as they are: objects built elsewhere, such as a library compiled from its own
    source with its own compiler (tools/libbuild.py). `syms` ({name: original address})
    sizes the placeholders for missing globals (see make_stubs)."""
    out = ctx.build / "ltcg"
    out.mkdir(parents=True, exist_ok=True)
    import objcache
    jobs, pch_objs = [], []
    for src in sources:
        flags, pch_obj = ctx.pch(src, [*ctx.flags_for(src), *ctx.gl_flags(src)])
        jobs.append((flags, src))
        if pch_obj is not None and pch_obj not in pch_objs:
            pch_objs.append(pch_obj)        # a /GL PCH's object must be linked (LNK2011)
    objs = objcache.compile_many(ctx.objcache, ctx.root, ctx.tool, ctx.cl, jobs, ctx.env, ctx.wp)
    objs = [*objs, *pch_objs, *extra_objs]

    dll, mapf = out / "test.dll", out / "test.map"
    # /OPT:NOICF: the original db DLL keeps byte-identical template copies at separate
    # addresses (e.g. four list<...>::clear), and folding ours would point a caller's
    # reference at whichever copy's name the map lists first.
    base = [*ctx.tool(ctx.link), "/nologo", "/DLL", "/NOENTRY", "/LTCG", "/OPT:REF", "/OPT:NOICF",
            "/FIXED:NO", "/MACHINE:X86", f"/MAP:{ctx.wp(mapf)}", f"/OUT:{ctx.wp(dll)}",
            *[f"/LIBPATH:{ctx.wp(p)}" for p in ctx.libpaths],
            *[f"/INCLUDE:{s}" for s in include_syms],
            "kernel32.lib", "user32.lib", "msvcrt.lib"]

    stub_obj = out / "stubs.obj"
    extra = []
    missing_prev = []
    rsp = out / "link.rsp"                      # thousands of objects overflow a command line
    for _attempt in range(3):
        args = base[len(ctx.tool(ctx.link)):] + [ctx.wp(o) for o in objs] + extra
        rsp.write_text("\n".join(f'"{a}"' for a in args) + "\n")
        r = subprocess.run([*ctx.tool(ctx.link), f"@{ctx.wp(rsp)}"],
                           capture_output=True, text=True, env=ctx.env)
        if r.returncode == 0:
            return dll, mapf
        missing = sorted({a or b for a, b in UNRESOLVED_RE.findall(r.stdout)} - set(missing_prev))
        missing = sorted(set(missing) | set(missing_prev))
        missing_prev = missing
        if not missing:
            raise RuntimeError(f"link failed:\n{r.stdout}{r.stderr}")
        make_stubs(ctx, missing, out / "stubs.asm", stub_obj, syms)
        extra = [ctx.wp(stub_obj)]
    raise RuntimeError(f"link still failing after stubbing:\n{r.stdout}")


STUB_MIN, STUB_MAX, STUB_DEFAULT = 4, 0x1000, 0x100


def stub_sizes(names, syms):
    """Bytes to give each placeholder: its extent in the original (up to the next symbol
    there), clamped to [STUB_MIN, STUB_MAX], or STUB_DEFAULT for a name with no address.

    A reference into a missing global at a non-zero offset (a GUID's +4, +8, +0xc) has to
    land inside that global's own placeholder. With 4-byte ones it hit the next one exactly,
    which the map then names (delta 0, so trusted) instead of falling back to the
    compiler's relocation name, and the match came out wrong."""
    syms = syms or {}
    vas = sorted(set(syms.values()))
    sizes = {}
    for n in names:
        va = syms.get(n)
        if va is None:
            sizes[n] = STUB_DEFAULT
            continue
        i = bisect.bisect_right(vas, va)
        extent = vas[i] - va if i < len(vas) else STUB_MAX
        sizes[n] = (min(max(extent, STUB_MIN), STUB_MAX) + 3) & ~3
    return sizes


def make_stubs(ctx, names, asm_path, obj_path, syms=None):
    """Placeholder definitions for not-yet-decompiled symbols, sized by stub_sizes.

    Each one is a label followed by `ORG $+size`, not `db size dup (0)`: ml.exe is slow at
    expanding dup (about 30 s for the 2014 exe's 2.4 MB of stubs), and the layout is the
    same. The `dd 0` at the end is needed: without real data after the last ORG, ml writes
    an empty section and every stub ends up at the same address."""
    lines = [".386", ".model flat", "option casemap:none", ".data"]
    sizes = stub_sizes(names, syms)
    for n in names:
        lines += [f"PUBLIC {n}", f"{n} LABEL BYTE", f"ORG $+{sizes[n]}"]
    lines += ["dd 0", "END"]
    asm_path.write_text("\n".join(lines) + "\n")
    r = subprocess.run([*ctx.tool(ctx.ml), "/nologo", "/c", "/coff", f"/Fo{ctx.wp(obj_path)}",
                        ctx.wp(asm_path)],
                       capture_output=True, text=True, env=ctx.env)
    if r.returncode:
        raise RuntimeError(f"stub assembly failed:\n{r.stdout}{r.stderr}")


def _branch_imm(ins):
    """For a direct call/jmp/jcc, return (imm_offset_in_insn, imm_size, target)."""
    if ins.group(1) or ins.group(7) or ins.group(2):   # JUMP, BRANCH_RELATIVE, CALL
        ops = ins.operands
        if len(ops) == 1 and ops[0].type == 2:            # X86_OP_IMM
            b = ins.bytes
            if b[0] in (0xE8, 0xE9) or (b[0] == 0x0F and 0x80 <= b[1] <= 0x8F):
                return len(b) - 4, 4, ops[0].imm & 0xFFFFFFFF
            return len(b) - 1, 1, ops[0].imm & 0xFFFFFFFF
    return None


def _disasm(code, va):
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    return list(md.disasm(code, va))


def our_extent(test_img, lmap, our_va, orig_size):
    """Bytes from our_va to the next symbol in our DLL, or, when it's the last one, to the
    end of its section minus the zero/int3 padding there (else switch tables after the code
    would be cut off). Never less than orig_size, so code ending in 00 bytes is kept.
    The next symbol only counts when it's in the same section: for the last function in
    .text it's in another one, and reading that far would fail and lose the tables."""
    nxt = lmap.next_after(our_va)
    rva = our_va - test_img.image_base
    for _n, srva, vsize, _rawptr, rawsize in test_img.sections:
        if srva <= rva < srva + max(vsize, rawsize):
            n = srva + min(vsize, rawsize) - rva
            if nxt and nxt - our_va <= n:
                return nxt - our_va
            if n <= orig_size:
                return orig_size
            data = test_img.read(our_va, n)
            return max(orig_size, len(data.rstrip(b"\0\xcc")))
    return nxt - our_va if nxt else orig_size


def make_resolver(name, our_va, extent, orig_va, test_img, orig_img, lmap, syms, obj_refs, extra=None):
    """Returns resolve(value, off=None): an absolute address in our linked DLL ->
    (label, the address it must have in the original exe, or None if unknown).
    `extra` ({our address: (label, original address)}) is consulted first: the
    function's exception-handler stub, which no symbol file names."""
    imports_t = test_img.imports()
    orig_iat_by_name = {v: k for k, v in orig_img.imports().items()}
    extra = extra or {}

    def resolve(value, off=None):
        if value in extra:
            return extra[value]
        if value in imports_t:
            imp = imports_t[value]
            return imp, orig_iat_by_name.get(imp)
        if our_va <= value < our_va + extent:
            # inside this function (e.g. its own switch table): same offset
            return f"{name}+0x{value - our_va:x}", orig_va + (value - our_va)
        n, delta = lmap.lookup(value)
        # names whose address holds only for the code being compared (a library's own copy
        # of a string literal, its file statics): see LinkMap.local
        local = getattr(lmap, "local", None) or {}
        # LTCG maps omit file statics, so a non-exact hit may be the wrong
        # neighbour; prefer the compiler's own name for this reference.
        unreliable = n is None or delta != 0
        if unreliable and off is not None and off in obj_refs:
            hint, addend = obj_refs[off]
            if hint in local or hint in syms:
                return hint if not addend else f"{hint}+0x{addend:x}", local.get(hint, syms.get(hint)) + addend
            return hint, None
        if unreliable:
            return f"0x{value:08x}", None
        if n in local or n in syms:
            return (n if not delta else f"{n}+0x{delta:x}"), local.get(n, syms.get(n)) + delta
        return (n if not delta else f"{n}+0x{delta:x}"), None

    return resolve


def ref_notes(ours, orig, our_va, orig_va, test_relocs, resolve):
    """Check every reference in `ours` (absolute ones from base relocations, and relative
    branches leaving the code) against the bytes the original has there. Returns
    (masked byte offsets, notes [(state, offset, label, note)])."""
    masked, notes = set(), []

    # absolute references (base relocations)
    for off in range(len(ours) - 3):
        if our_va + off in test_relocs:
            masked.update(range(off, off + 4))
            val = int.from_bytes(ours[off:off + 4], "little")
            label, expected = resolve(val, off)
            actual = int.from_bytes(orig[off:off + 4], "little") if off + 4 <= len(orig) else None
            if expected is None:
                notes.append(("?", off, label, f"unknown in original; original has 0x{actual or 0:08x}"))
            elif expected == actual:
                notes.append(("ok", off, label, f"0x{actual:08x}"))
            else:
                notes.append(("BAD", off, label, f"expected 0x{expected:08x}, original has 0x{actual or 0:08x}"))

    # relative branches leaving the function
    oi = {i.address - orig_va: i for i in _disasm(orig, orig_va)}
    for ins in _disasm(ours, our_va):
        bi = _branch_imm(ins)
        if not bi:
            continue
        imm_off, imm_size, target = bi
        if our_va <= target < our_va + len(ours):
            continue                               # internal jump: bytes must match as-is
        off = ins.address - our_va
        masked.update(range(off + imm_off, off + imm_off + imm_size))
        label, expected = resolve(target)
        o = oi.get(off)
        obi = _branch_imm(o) if o is not None else None
        actual = obi[2] if obi else None
        if expected is None:
            notes.append(("?", off, label, f"unknown in original; original goes to "
                          + (f"0x{actual:08x}" if actual is not None else "?")))
        elif expected == actual:
            notes.append(("ok", off, label, f"0x{actual:08x}"))
        else:
            notes.append(("BAD", off, label, "expected 0x%08x, original goes to %s"
                          % (expected, f"0x{actual:08x}" if actual is not None else "?")))
    return masked, notes


def rewrite_refs(code, our_va, orig_va, relocs_t, resolve, internal_len=None):
    """Fingerprint mode: `code` with every reference rewritten to what the original must
    hold there if the reference is right. Branches below `internal_len` (default: the
    code) stay inside it. Returns (bytes, notes)."""
    internal_len = len(code) if internal_len is None else internal_len
    out = bytearray(code)
    notes = []

    # absolute references (base relocations)
    for off in range(len(code) - 3):
        if our_va + off in relocs_t:
            label, expected = resolve(int.from_bytes(code[off:off + 4], "little"), off)
            if expected is None:
                notes.append(("?", off, label, "unknown in original"))
            else:
                out[off:off + 4] = (expected & 0xFFFFFFFF).to_bytes(4, "little")
                notes.append(("ok", off, label, f"0x{expected:08x}"))

    # relative branches leaving the function
    for ins in _disasm(code, our_va):
        bi = _branch_imm(ins)
        if not bi:
            continue
        imm_off, imm_size, target = bi
        if our_va <= target < our_va + internal_len:
            continue
        off = ins.address - our_va
        label, expected = resolve(target)
        if expected is None:
            notes.append(("?", off, label, "unknown in original"))
            continue
        disp = expected - (orig_va + off + ins.size)
        if imm_size == 1 and not -128 <= disp <= 127:
            notes.append(("BAD", off, label, f"short jump can't reach 0x{expected:08x} from the original"))
            continue
        out[off + imm_off:off + imm_off + imm_size] = (disp & ((1 << (8 * imm_size)) - 1)).to_bytes(imm_size, "little")
        notes.append(("ok", off, label, f"0x{expected:08x}"))
    return bytes(out), notes

def _compare(name, orig_img, orig_va, orig_size, test_img, lmap, syms, obj_refs=None, extra=None):
    """Compare one function's own code (compare() adds its EH funclets). Returns a result dict like the obj-mode matcher.

    obj_refs: {offset: (symbol, addend)} from the plain (non-/GL) compile of the
    same function; used to name references the LTCG map cannot (file statics).
    """
    obj_refs = obj_refs or {}
    our_va = lmap.by_name.get(name)
    if our_va is None:
        return {"status": "ERROR", "detail": "not emitted by the linker (inlined, or "
                "nothing references it yet; exported functions are kept automatically)"}

    our_len = our_extent(test_img, lmap, our_va, orig_size)
    try:
        ours = test_img.read(our_va, our_len)
    except ValueError:
        ours = test_img.read(our_va, orig_size)
    ours = ours.rstrip(b"\xcc")
    # the linker may pad with int3; keep at least up to the original size
    orig = orig_img.read(orig_va, orig_size)

    # Switch jump tables: the compiler places them right after the code, but
    # the original's extent (from Ghidra) stops at the code end. If our extra
    # bytes are tables pointing back into the function, compare the tables
    # separately (as offsets from the function start) and trim them off.
    table_note = None
    if len(ours) > len(orig):
        relocs_t = test_img.base_relocs()
        start = len(orig)
        while start < len(ours) and ours[start] in (0xCC, 0x90, 0x8D) and (our_va + start) not in relocs_t:
            start += 1
        start = (start + 3) & ~3 if (our_va + ((start + 3) & ~3)) in relocs_t else start
        if our_va + start in relocs_t:
            tail = ours[start:]
            try:
                orig_tail = orig_img.read(orig_va + start, len(tail))
            except ValueError:
                orig_tail = b""
            # jump tables (relocated dwords: compared as offsets from the function start)
            # and byte index tables (compared as they are), in whatever order they come:
            # a function with two switches has table, index table, table
            ok, k = True, 0
            while k < len(tail) and ok:
                if k + 4 <= len(tail) and (our_va + start + k) in relocs_t:
                    t_ours = int.from_bytes(tail[k:k + 4], "little") - our_va
                    t_orig = int.from_bytes(orig_tail[k:k + 4], "little") - orig_va if len(orig_tail) >= k + 4 else None
                    ok = t_ours == t_orig
                    k += 4
                else:
                    ok = k < len(orig_tail) and tail[k] == orig_tail[k]
                    k += 1
            table_note = ("ok" if ok else "BAD", start, "switch tables",
                          f"{len(tail)} bytes after code " + ("identical" if ok else "differ"))
            ours = ours[:len(orig)]

    test_relocs = test_img.base_relocs()
    resolve = make_resolver(name, our_va, max(our_len, len(ours)), orig_va,
                            test_img, orig_img, lmap, syms, obj_refs, extra)

    masked, notes = ref_notes(ours, orig, our_va, orig_va, test_relocs, resolve)
    if table_note:
        notes.insert(0, table_note)

    n = min(len(ours), len(orig))
    byte_diffs = [i for i in range(n) if i not in masked and ours[i] != orig[i]]
    size_note = "" if len(ours) == len(orig) else \
        f"size differs: ours {len(ours)} bytes, original {len(orig)} bytes"
    bad = any(s == "BAD" for s, *_ in notes)
    unknown = any(s == "?" for s, *_ in notes)
    if not byte_diffs and not bad and not size_note:
        status = "MATCH?" if unknown else "MATCH"
    else:
        status = "DIFF"
    bad_offs = {o for s, o, *_ in notes if s == "BAD"}
    return {"status": status, "va": orig_va, "our_va": our_va, "ours": ours, "orig": orig,
            "orig_full": orig, "byte_diffs": byte_diffs, "relocs": notes,
            "size_note": size_note,
            "masked": {m for m in masked if not any(b <= m < b + 4 for b in bad_offs)}}


def _compare_fp(name, fp, orig_va, test_img, lmap, syms, obj_refs=None, extra=None):
    """_compare() without the exe: `fp` is a fingerprint.FingerprintImage.

    Every reference in our function is rewritten to the value the original must
    hold there if the reference is right (absolute: the target's address; relative
    branches: the displacement from the original's address), then the whole thing
    is hashed and checked against the original's hash. Same statuses as compare(),
    except a function with references we can't place is UNVERIFIED rather than
    MATCH? (without the original bytes there's nothing to check them against).
    """
    from fingerprint import digest
    obj_refs = obj_refs or {}
    entry = fp.funcs.get(orig_va)
    if entry is None:
        return {"status": "UNVERIFIED", "detail": "no fingerprint (its pieces aren't one block "
                "from the entry, or the fingerprints predate split functions)",
                "relocs": [], "size_note": ""}
    orig_size, code_hash, ext_len, ext_hash = entry

    our_va = lmap.by_name.get(name)
    if our_va is None:
        return {"status": "ERROR", "detail": "not emitted by the linker (inlined, or "
                "nothing references it yet; exported functions are kept automatically)"}

    our_len = our_extent(test_img, lmap, our_va, orig_size)
    try:
        ours = test_img.read(our_va, our_len)
    except ValueError:
        ours = test_img.read(our_va, orig_size)
    ours = ours.rstrip(b"\xcc")
    relocs_t = test_img.base_relocs()

    # switch tables after the code: same detection as compare()
    tail_start, tail = None, b""
    if len(ours) > orig_size:
        start = orig_size
        while start < len(ours) and ours[start] in (0xCC, 0x90, 0x8D) and (our_va + start) not in relocs_t:
            start += 1
        start = (start + 3) & ~3 if (our_va + ((start + 3) & ~3)) in relocs_t else start
        if our_va + start in relocs_t:
            tail_start, tail = start, ours[start:]
    code = ours[:orig_size] if tail_start is not None else ours
    if len(code) != orig_size:
        return {"status": "DIFF", "va": orig_va, "ours": ours, "relocs": [],
                "size_note": f"size differs: ours {len(code)} bytes, original {orig_size} bytes"}

    resolve = make_resolver(name, our_va, max(our_len, len(ours)), orig_va,
                            test_img, fp, lmap, syms, obj_refs, extra)
    out, notes = rewrite_refs(code, our_va, orig_va, relocs_t, resolve, len(ours))
    out = bytearray(out)

    if any(s == "?" for s, *_ in notes):
        return {"status": "UNVERIFIED", "va": orig_va, "ours": ours, "relocs": notes, "size_note": "",
                "detail": "some references aren't in symbols.txt, so the code can't be checked"}
    if any(s == "BAD" for s, *_ in notes):
        return {"status": "DIFF", "va": orig_va, "ours": ours, "relocs": notes, "size_note": ""}

    if tail_start is None:
        same = digest(orig_va, out) == code_hash
    else:
        # tables point back into the function: same offsets in the original
        # (every relocated dword, wherever it is: two switches give table, index, table)
        t = bytearray(tail)
        k = 0
        while k + 4 <= len(t):
            if (our_va + tail_start + k) in relocs_t:
                rel = int.from_bytes(t[k:k + 4], "little") - our_va
                t[k:k + 4] = ((orig_va + rel) & 0xFFFFFFFF).to_bytes(4, "little")
                k += 4
            else:
                k += 1
        ext = bytes(out) + ours[orig_size:tail_start] + bytes(t)
        if not ext_hash or len(ext) > ext_len:
            same = False
        else:
            same = digest(orig_va, ext + b"\xcc" * (ext_len - len(ext))) == ext_hash
        notes.append(("ok" if same else "BAD", tail_start, "switch tables",
                      f"{len(tail)} bytes after code " + ("identical" if same else "differ")))
    return {"status": "MATCH" if same else "DIFF", "va": orig_va, "ours": ours,
            "relocs": notes, "size_note": ""}


def compare(name, orig_img, orig_va, orig_size, test_img, lmap, syms, obj_refs=None):
    """Compare one function, and its exception-handling funclets with it (tools/eh.py).
    Returns a result dict like the obj-mode matcher, plus "eh": the funclet checks."""
    import eh
    head = eh._try_read(orig_img.read, orig_va, min(max(orig_size, 6), eh.PROLOGUE_SCAN))
    orig = eh.parent_model(orig_img.read, orig_img.imports(), orig_va, head or b"", eh.orig_bound())
    if orig is not None:
        orig["import_stubs"] = eh.orig_import_stubs(orig_img, orig)
    ours = _our_eh(name, test_img, lmap)
    res = _compare(name, orig_img, orig_va, orig_size, test_img, lmap, syms, obj_refs,
                   eh.stub_refs(orig, ours))
    return _with_eh(name, res, orig, ours, orig_img, orig_va, orig_size, test_img, lmap, syms, False)


def compare_fp(name, fp, orig_va, test_img, lmap, syms, obj_refs=None):
    """compare() without the exe: `fp` is a fingerprint.FingerprintImage (see _compare_fp);
    the funclets are checked against data/eh.json."""
    import eh
    if getattr(fp, "eh", None) is None:     # no eh.json for this module: funclets unchecked
        return _compare_fp(name, fp, orig_va, test_img, lmap, syms, obj_refs)
    orig = fp.eh["parents"].get(orig_va)
    if orig is not None:
        orig = dict(orig, import_stubs=fp.eh["import_stubs"])
    ours = _our_eh(name, test_img, lmap)
    res = _compare_fp(name, fp, orig_va, test_img, lmap, syms, obj_refs, eh.stub_refs(orig, ours))
    entry = fp.funcs.get(orig_va)
    orig_size = entry[0] if entry else 0
    return _with_eh(name, res, orig, ours, fp, orig_va, orig_size, test_img, lmap, syms, True)


def _our_eh(name, test_img, lmap):
    """The EH side of our copy of `name` (tools/eh.py parent_model), or None."""
    import eh
    our_va = lmap.by_name.get(name)
    if our_va is None:
        return None
    nxt = lmap.next_after(our_va)               # don't read into the next function's prologue
    n = min(eh.PROLOGUE_SCAN, nxt - our_va) if nxt else eh.PROLOGUE_SCAN
    head = eh._try_read(test_img.read, our_va, n)
    return eh.parent_model(test_img.read, test_img.imports(), our_va, head or b"", lmap.next_after)


def _with_eh(name, res, orig, ours, orig_img, orig_va, orig_size, test_img, lmap, syms, fp_mode):
    import eh
    if res["status"] == "ERROR":
        return res
    our_va = lmap.by_name.get(name)
    ours_len = len(res.get("ours") or b"")
    checks = eh.check(orig, ours, test_img, lmap, syms, orig_img, fp_mode,
                      (our_va, ours_len), (orig_va, orig_size))
    res["eh"] = checks
    res["status"] = eh.merge_status(res["status"], checks, fp_mode)
    return res
