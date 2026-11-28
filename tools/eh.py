"""C++ exception handling: map the compiler's EH funclets to their parent function and
check them as part of it.

MSVC splits a function with try/catch, or with local objects that need destroying,
into three pieces:

  the function   registers a handler stub in its prologue:
                     push -1 / push <stub> / mov eax, fs:[0]
  the stub       mov eax, <FuncInfo> / jmp __CxxFrameHandler3
                 (with a /GS cookie check in front when the function has a cookie)
  funclets       the unwind actions that destroy locals, and the catch blocks

FuncInfo (in .rdata) lists the funclets: one unwind action per state, and one
handler per catch clause. None of this can be written as source: it is generated
from the parent's source. So the funclets and the stub are out of scope as tasks
(`c5d scope` files them as `eh_funclet`, naming the parent), and `c5d match`
compares them when it compares the parent:

  - FuncInfo's shape: states, what each unwinds to, try blocks, catch clauses
    (adjectives, caught type by name, where the object goes)
  - each funclet and the stub, byte for byte, the same way functions are compared;
    funclets are paired by what they do (unwind state i, catch clause t.c), not by
    address, since the linker folds identical stubs and funclets across functions.

A parent only MATCHes when all of that does. Without the exe (fingerprint mode) the
original side comes from data/eh.json, which `c5d fingerprint` writes: addresses,
sizes, hashes and the table shape, no game code.
"""
import json
import struct
from pathlib import Path

MAGICS = (0x19930520, 0x19930521, 0x19930522)
NORETURN = ("_CxxThrowException", "abort", "exit", "_exit", "_invalid_parameter_noinfo")
PROLOGUE_SCAN = 64          # the handler is registered in the first few instructions
STUB_SCAN = 64              # a /GS stub has ~27 bytes before `mov eax, FuncInfo`
FS0 = b"\x64\xa1\x00\x00\x00\x00"       # mov eax, fs:[0]
FS0_STORE = b"\x64\x89\x25\x00\x00\x00\x00"    # mov fs:[0], esp


def _u32(b, o=0):
    return struct.unpack_from("<I", b, o)[0]


def _try_read(read, va, n):
    """read(va, n), shrinking n at the end of a section; None if unreadable."""
    while n > 0:
        try:
            return read(va, n)
        except ValueError:
            n //= 2
    return None


def stub_ref(code):
    """The handler stub a function's prologue registers, or None.

    The frame registration is `push -1`, `push <stub>`, `push fs:[0]`, `mov fs:[0], esp`,
    which the scheduler interleaves with the prologue: the stub is the first
    `push imm32` after `push -1`, before fs:[0] is written. The CRT's helper form is
    `mov eax, <stub>` / `call __EH_prolog3...`."""
    import capstone
    code = code[:PROLOGUE_SCAN]
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    seen_m1 = False
    prev = None
    for ins in md.disasm(code, 0):
        b = bytes(ins.bytes)
        if b == b"\x6a\xff":
            seen_m1 = True
        elif seen_m1 and b[0] == 0x68 and len(b) == 5:
            return _u32(b, 1)
        elif b == FS0_STORE:
            return None
        if prev is not None and prev[0] == 0xB8 and len(prev) == 5 and b[0] == 0xE8:
            return _u32(prev, 1)
        prev = b
    return None


def parse_stub(read, stub):
    """(FuncInfo address, stub length) for a handler stub, or None if it isn't one."""
    b = _try_read(read, stub, STUB_SCAN)
    if not b:
        return None
    for i in range(len(b) - 6):
        if b[i] != 0xB8:
            continue
        if b[i + 5] == 0xE9:
            n = i + 10
        elif b[i + 5:i + 7] == b"\xff\x25":
            n = i + 11
        else:
            continue
        fi = _u32(b, i + 1)
        m = _try_read(read, fi, 4)
        if m and _u32(m) & 0x1FFFFFFF in MAGICS:
            return fi, n
    return None


def _cstr(read, va, limit=256):
    b = _try_read(read, va, limit) or b""
    return b.split(b"\0", 1)[0].decode("latin-1")


def parse_funcinfo(read, fi):
    """FuncInfo -> (shape, uses). `shape` holds everything except addresses (so two
    images can be compared directly); `uses` is [(label, funclet address)]."""
    head = read(fi, 36)
    magic = _u32(head) & 0x1FFFFFFF
    max_state, p_unwind, n_try, p_try, n_ip, _p_ip = struct.unpack_from("<iIiIiI", head, 4)
    p_es = _u32(head, 28) if magic >= 0x19930521 else 0
    flags = _u32(head, 32) if magic >= 0x19930522 else 0
    unwind, uses = [], []
    for s in range(max(max_state, 0)):
        to_state, action = struct.unpack("<iI", read(p_unwind + 8 * s, 8))
        unwind.append([to_state, bool(action)])
        if action:
            uses.append((f"unwind {s}", action))
    tries = []
    for t in range(max(n_try, 0)):
        lo, hi, catch_high, n_catch, p_handlers = struct.unpack("<iiiiI", read(p_try + 20 * t, 20))
        catches = []
        for c in range(max(n_catch, 0)):
            adj, p_type, disp, handler = struct.unpack("<IIiI", read(p_handlers + 16 * c, 16))
            catches.append([adj, _cstr(read, p_type + 8) if p_type else None, disp])
            uses.append((f"catch {t}.{c}", handler))
        tries.append([lo, hi, catch_high, catches])
    shape = {"magic": f"0x{magic:08x}", "states": unwind, "tries": tries,
             "ip_map": n_ip, "es_types": bool(p_es), "flags": flags}
    return shape, uses


def import_at(read, imports, va):
    """The import a `jmp [IAT]` stub at va forwards to, or None."""
    b = _try_read(read, va, 6)
    if b and b[:2] == b"\xff\x25":
        return imports.get(_u32(b, 2))
    return None


def code_length(read, imports, va, limit=4096, bound=None):
    """Length of a funclet or stub: decode until an unconditional jmp, ret or call to a
    noreturn import (_CxxThrowException, ...) with no branch inside the code jumping past
    it. `bound` caps it (the next known code address)."""
    import capstone
    if bound is not None:
        limit = min(limit, bound - va)
    code = _try_read(read, va, limit)
    if not code:
        return 0
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    far = va
    for ins in md.disasm(code, va):
        b, nxt = ins.bytes, ins.address + ins.size
        target = None
        if b[0] in (0xE8, 0xE9, 0xEB) or 0x70 <= b[0] <= 0x7F or (b[0] == 0x0F and 0x80 <= b[1] <= 0x8F):
            try:
                target = int(ins.op_str, 16)
            except ValueError:
                target = None
        if target is not None and b[0] != 0xE8 and target > far and target < va + len(code):
            far = target
        name = None
        if b[0] == 0xE8 and target is not None:
            name = import_at(read, imports, target)
        elif b[:2] == b"\xff\x15":
            name = imports.get(_u32(b, 2))
        noreturn = name is not None and name.split("!")[-1] in NORETURN
        terminal = ins.mnemonic in ("jmp", "ret", "retn") or noreturn
        if terminal and nxt > far:
            return nxt - va
        if ins.mnemonic == "int3":
            return ins.address - va
    return len(code)


def parent_model(read, imports, parent_va, parent_code, bound=None):
    """The EH side of one function: None if it registers no handler, else
    {stub, stub_size, funcinfo, shape, uses, code: {va: size}}.
    `bound(va)` gives the next known code address after va (or None)."""
    stub = stub_ref(parent_code)
    if stub is None:
        return None
    st = parse_stub(read, stub)
    if st is None:
        return None
    fi, stub_size = st
    shape, uses = parse_funcinfo(read, fi)
    addrs = sorted({a for _l, a in uses} | {stub})
    code = {}
    for i, a in enumerate(addrs):
        if a == stub:
            code[a] = stub_size
            continue
        nxt = [x for x in addrs[i + 1:] if x > a]
        b = bound(a) if bound else None
        cap = min([x for x in (nxt[0] if nxt else None, b) if x is not None], default=None)
        code[a] = code_length(read, imports, a, bound=cap)
    return {"stub": stub, "stub_size": stub_size, "funcinfo": fi, "shape": shape,
            "uses": uses, "code": code}


def scan(img, funcs):
    """{parent address: model} for every function in `funcs` ([(address, size)]) that
    registers a handler, from the original image."""
    import bisect
    entries = sorted(a for a, _s in funcs)

    def bound(va):
        i = bisect.bisect_right(entries, va)
        return entries[i] if i < len(entries) else None

    imports = img.imports()
    out = {}
    for a, size in funcs:
        code = _try_read(img.read, a, min(max(size, 6), PROLOGUE_SCAN))
        if not code:
            continue
        m = parent_model(img.read, imports, a, code, bound)
        if m:
            out[a] = m
    return out


_BOUND = {}


def orig_bound():
    """bound(va) for the original: the next function entry in data/functions.csv."""
    import bisect
    import config
    key = str(config.module().data)
    if key not in _BOUND:
        entries = sorted(int(r["entry"], 16) for r in config.load_functions())

        def bound(va, entries=entries):
            i = bisect.bisect_right(entries, va)
            return entries[i] if i < len(entries) else None
        _BOUND[key] = bound
    return _BOUND[key]


def funclet_owners(models):
    """{funclet or stub address: [parent addresses]} (folded stubs have several)."""
    own = {}
    for p, m in models.items():
        for a in m["code"]:
            own.setdefault(a, []).append(p)
    return own


# --- data/eh.json (fingerprint mode) ---------------------------------------------------

def export(img, funcs, path, build_hash):
    """Write data/eh.json: every EH parent's table shape and its funclets' addresses,
    sizes and hashes, plus the import stubs their jumps go to. No code."""
    from fingerprint import digest
    import capstone
    models = scan(img, funcs)
    imports = img.imports()
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    stubs = {}
    parents = {}
    for p, m in sorted(models.items()):
        code = {}
        for a, n in sorted(m["code"].items()):
            data = img.read(a, n)
            code[f"0x{a:08x}"] = {"size": n, "hash": digest(a, data)}
            for ins in md.disasm(data, a):
                if ins.bytes[0] in (0xE8, 0xE9):
                    t = int(ins.op_str, 16)
                    name = import_at(img.read, imports, t)
                    if name:
                        stubs[name] = f"0x{t:08x}"
        parents[f"0x{p:08x}"] = {
            "stub": f"0x{m['stub']:08x}", "funcinfo": f"0x{m['funcinfo']:08x}",
            "shape": m["shape"], "uses": [[l, f"0x{a:08x}"] for l, a in m["uses"]],
            "code": code}
    data = {"format": 1, "build_hash": build_hash, "import_stubs": dict(sorted(stubs.items())),
            "parents": parents}
    Path(path).write_text(json.dumps(data, indent=1) + "\n", encoding="utf-8")
    return len(parents)


def load(path):
    """data/eh.json -> {"import_stubs": {...}, "parents": {va: model with ints}}, or None."""
    path = Path(path)
    if not path.exists():
        return None
    d = json.loads(path.read_text(encoding="utf-8"))
    parents = {}
    for p, m in d["parents"].items():
        parents[int(p, 16)] = {
            "stub": int(m["stub"], 16), "funcinfo": int(m["funcinfo"], 16), "shape": m["shape"],
            "uses": [(l, int(a, 16)) for l, a in m["uses"]],
            "code": {int(a, 16): c["size"] for a, c in m["code"].items()},
            "hash": {int(a, 16): c["hash"] for a, c in m["code"].items()}}
    return {"build_hash": d.get("build_hash"), "import_stubs": {k: int(v, 16) for k, v in d["import_stubs"].items()},
            "parents": parents}


# --- comparison --------------------------------------------------------------------------

def _shape_diff(a, b):
    """First difference between two FuncInfo shapes, in words, or None."""
    if a == b:
        return None
    for k in ("magic", "flags", "ip_map", "es_types"):
        if a[k] != b[k]:
            return f"{k}: ours {b[k]}, original {a[k]}"
    if len(a["states"]) != len(b["states"]):
        return f"states: ours {len(b['states'])}, original {len(a['states'])}"
    for i, (x, y) in enumerate(zip(a["states"], b["states"])):
        if x != y:
            return (f"state {i}: ours unwinds to {y[0]}{' (no action)' if not y[1] else ''}, "
                    f"original to {x[0]}{' (no action)' if not x[1] else ''}")
    if len(a["tries"]) != len(b["tries"]):
        return f"try blocks: ours {len(b['tries'])}, original {len(a['tries'])}"
    for i, (x, y) in enumerate(zip(a["tries"], b["tries"])):
        if x[:3] != y[:3]:
            return f"try {i}: ours states {y[0]}..{y[1]} catch {y[2]}, original {x[0]}..{x[1]} catch {x[2]}"
        if len(x[3]) != len(y[3]):
            return f"try {i}: ours {len(y[3])} catch clauses, original {len(x[3])}"
        for c, (cx, cy) in enumerate(zip(x[3], y[3])):
            if cx != cy:
                return f"catch {i}.{c}: ours {cy}, original {cx}"
    return "tables differ"


def check(orig, ours, test_img, lmap, syms, orig_img, fp_mode, our_parent=None, orig_parent=None):
    """Compare the EH side of a parent. `orig`/`ours` are parent models (None when that
    side registers no handler); `orig` also has "import_stubs" ({name: address}) and, in
    fingerprint mode, "hash" ({address: hash}), where `orig_img` is the FingerprintImage.
    `our_parent`/`orig_parent` are (va, size).

    Returns [{"state": "ok"|"BAD"|"?", "label", "detail", "res"?}]: one entry for the
    table, one per funclet and the stub. "res" is a compare()-style dict for printing a
    diff (exe mode)."""
    if orig is None and ours is None:
        return []
    if orig is None:
        return [{"state": "BAD", "label": "EH", "detail": "ours registers an exception handler, the original doesn't"}]
    if ours is None:
        return [{"state": "BAD", "label": "EH", "detail": "the original registers an exception handler, ours doesn't"}]
    out = []
    diff = _shape_diff(orig["shape"], ours["shape"])
    out.append({"state": "BAD" if diff else "ok", "label": "EH table",
                "detail": diff or f"{len(orig['shape']['states'])} states, "
                                  f"{sum(len(t[3]) for t in orig['shape']['tries'])} catch clauses"})

    # pair funclets by what they do
    pairs = {orig["stub"]: ours["stub"]}
    labels = {orig["stub"]: "stub"}
    ours_by_label = dict(ours["uses"])
    for label, a in orig["uses"]:
        b = ours_by_label.get(label)
        if b is None:
            continue                    # already reported as a table difference
        if pairs.get(a, b) != b:
            out.append({"state": "BAD", "label": f"EH {label}",
                        "detail": "ours shares funclets differently from the original"})
            continue
        pairs[a] = b
        labels.setdefault(a, label)
    reverse = {}
    for a, b in pairs.items():
        reverse.setdefault(b, a)

    for a, b in sorted(pairs.items()):
        label = labels[a]
        res = _compare_code(a, b, label, orig, ours, test_img, lmap, syms, orig_img,
                            our_parent, orig_parent, pairs, reverse, fp_mode)
        out.append(res)
    return out


def _resolver(label, our_va, our_len, orig_va, orig, ours, test_img, lmap, syms, orig_img,
              our_parent, orig_parent, reverse):
    import ltcg
    base = ltcg.make_resolver(label, our_va, our_len, orig_va, test_img, orig_img, lmap, syms, {})
    imports_t = test_img.imports()
    stubs = orig.get("import_stubs") or {}

    def resolve(value, off=None):
        if our_parent and our_parent[0] <= value < our_parent[0] + our_parent[1] and orig_parent:
            d = value - our_parent[0]
            return f"parent+0x{d:x}", orig_parent[0] + d
        for b, n in ours["code"].items():
            if b <= value < b + n and b in reverse:
                return f"funclet 0x{b:08x}+0x{value - b:x}", reverse[b] + (value - b)
        if value == ours["funcinfo"]:
            return "FuncInfo", orig["funcinfo"]
        name = import_at(test_img.read, imports_t, value)
        if name is not None:
            return f"{name} (import stub)", stubs.get(name)
        return base(value, off)

    return resolve


def _compare_code(a, b, label, orig, ours, test_img, lmap, syms, orig_img, our_parent,
                  orig_parent, pairs, reverse, fp_mode):
    import ltcg
    n_orig, n_ours = orig["code"][a], ours["code"][b]
    name = f"EH {label}"
    code = test_img.read(b, n_ours)
    resolve = _resolver(name, b, n_ours, a, orig, ours, test_img, lmap, syms, orig_img,
                        our_parent, orig_parent, reverse)
    relocs_t = test_img.base_relocs()
    if fp_mode:
        if n_ours != n_orig:
            return {"state": "BAD", "label": name, "detail": f"size differs: ours {n_ours} bytes, original {n_orig}"}
        from fingerprint import digest
        out, notes = ltcg.rewrite_refs(code, b, a, relocs_t, resolve)
        if any(s == "?" for s, *_ in notes):
            return {"state": "?", "label": name, "detail": "references not in symbols.txt: "
                    + ", ".join(l for s, _o, l, _n in notes if s == "?")}
        if any(s == "BAD" for s, *_ in notes):
            return {"state": "BAD", "label": name, "detail": "; ".join(f"{l}: {n}" for s, _o, l, n in notes if s == "BAD")}
        same = digest(a, out) == orig["hash"][a]
        return {"state": "ok" if same else "BAD", "label": name,
                "detail": f"{n_orig} bytes" + ("" if same else " differ")}

    orig_code = orig_img.read(a, n_orig)
    masked, notes = ltcg.ref_notes(code, orig_code, b, a, relocs_t, resolve)
    n = min(len(code), len(orig_code))
    byte_diffs = [i for i in range(n) if i not in masked and code[i] != orig_code[i]]
    bad = any(s == "BAD" for s, *_ in notes)
    unknown = [l for s, _o, l, _n in notes if s == "?"]
    if byte_diffs or bad or n_ours != n_orig:
        detail = (f"size differs: ours {n_ours} bytes, original {n_orig}" if n_ours != n_orig
                  else "; ".join(f"{l}: {nt}" for s, _o, l, nt in notes if s == "BAD") or "bytes differ")
        state = "BAD"
    elif unknown:
        state, detail = "?", "references not in symbols.txt: " + ", ".join(unknown)
    else:
        state, detail = "ok", f"{n_orig} bytes"
    bad_offs = {o for s, o, *_ in notes if s == "BAD"}
    res = {"va": a, "ours": code, "orig": orig_code, "orig_full": orig_code, "byte_diffs": byte_diffs,
           "masked": {m for m in masked if not any(o <= m < o + 4 for o in bad_offs)}, "relocs": notes}
    return {"state": state, "label": name, "detail": detail, "res": res}


def orig_import_stubs(orig_img, model):
    """Exe mode: the import stubs the original's funclets jump to ({name: address})."""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    imports = orig_img.imports()
    out = {}
    for a, n in model["code"].items():
        for ins in md.disasm(orig_img.read(a, n), a):
            if ins.bytes[0] in (0xE8, 0xE9):
                t = int(ins.op_str, 16)
                name = import_at(orig_img.read, imports, t)
                if name:
                    out[name] = t
    return out


def stub_refs(orig, ours):
    """{our stub address: (label, original stub address)} for resolving the parent's own
    `push <stub>`, or {} unless both sides register a handler."""
    if orig is None or ours is None:
        return {}
    return {ours["stub"]: ("EH handler stub", orig["stub"])}


def merge_status(status, eh_results, fp_mode):
    """A parent's status once its EH side is checked."""
    if not eh_results or status not in ("MATCH", "MATCH?", "UNVERIFIED"):
        return status
    if any(r["state"] == "BAD" for r in eh_results):
        return "DIFF"
    if any(r["state"] == "?" for r in eh_results):
        return "UNVERIFIED" if fp_mode else ("MATCH?" if status == "MATCH" else status)
    return status
