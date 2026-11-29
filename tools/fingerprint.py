"""Function fingerprints: verify matches without the game exe.

`c5d fingerprint` (needs the exe) writes, for every function in data/functions.csv:

    data/fingerprints.csv   address, size, code hash, extent length, extent hash
    data/fingerprints.json  image base, build hash (setup_env.build_hash), the import table (IAT slot -> name)
                            and the export table (name -> address)
    data/eh.json            exception-handling funclets by parent function: FuncInfo's shape and
                            each funclet's address, size and hash (tools/eh.py)

A hash is SHA-256 over the function's original bytes (salted with its address,
truncated to 128 bits). The extent covers the code plus everything up to the next
function (switch tables and padding). Neither file holds any game code: a hash
can't be turned back into bytes, and the rest is addresses and names.

To compare, the matcher rewrites every reference in our compiled function to
what the original must contain there if the reference is right (the target's
address from symbols.txt), then hashes the result. Equal hashes mean identical
code and identical references, which is what MATCH means in exe mode too.
What it can't do is show *where* a DIFF differs; use the exe locally for that.
"""
import csv
import hashlib
import json
from pathlib import Path

import config  # noqa: E402  (tools/ is on sys.path wherever these run)

ROOT = Path(__file__).resolve().parent.parent
CSV_PATH = config.module().data / "fingerprints.csv"
META_PATH = config.module().data / "fingerprints.json"
EH_PATH = config.module().data / "eh.json"         # EH funclets by parent (tools/eh.py)
MAX_EXTENT = 4096          # switch tables live right after the code; cap the hashed tail
SALT = b"c5d-fp1"


def digest(va, data):
    return hashlib.sha256(SALT + va.to_bytes(4, "little") + bytes(data)).hexdigest()[:32]


def _tables_end(va, size, ext, relocs):
    """How much of `ext` (the bytes from `va` to the next listed function) the extent
    hash covers. Normally all of it. But when the function's switch tables are followed
    by more code on a 16-byte boundary (after int3 padding, or right after them), that code is a function
    the list is missing, which our build can't reproduce after this one, so the extent
    stops at that boundary. The tables are found the way ltcg._compare_fp finds ours:
    after the code and its padding, absolute addresses (relocated) into the function."""
    s = size
    while s < len(ext) and ext[s] in (0xCC, 0x90, 0x8D) and va + s not in relocs:
        s += 1
    if va + ((s + 3) & ~3) in relocs:
        s = (s + 3) & ~3
    k = s
    while (k + 4 <= len(ext) and va + k in relocs
           and va <= int.from_bytes(ext[k:k + 4], "little") < va + size):
        k += 4
    if k == s:
        return len(ext)                    # no switch table: the extent isn't used
    # Code can also start right where the jump table ends. A byte index table can sit
    # there too, but its entries are indices into the jump table, so its first byte is
    # less than the number of entries, which an instruction's first byte here isn't.
    n = (k - s) // 4
    if k < len(ext) and (va + k) % 16 == 0 and ext[k] != 0xCC and ext[k] >= n:
        return k
    for p in range(k + 1, len(ext)):
        if (va + p) % 16 == 0 and ext[p - 1] == 0xCC and ext[p] != 0xCC:
            return p
    return len(ext)


def export(image, rows, build_hash):
    """Write fingerprints for every function in `rows` (the function list, from
    config.load_functions()) that is one block from its entry, split ones included
    (config.function_sizes). Returns the row count."""
    entries = sorted(int(r["entry"], 16) for r in rows)
    nxt = {a: b for a, b in zip(entries, entries[1:])}
    relocs = image.base_relocs()

    out = []
    for va, size in sorted(config.function_sizes(rows).items()):
        try:
            code = image.read(va, size)
        except ValueError:
            continue
        ext_len = min(nxt.get(va, va + size) - va, MAX_EXTENT)
        ext_hash = ""
        if ext_len > size:
            while ext_len > size:          # section end: shrink until readable
                try:
                    ext = image.read(va, ext_len)
                    ext_len = _tables_end(va, size, ext, relocs)
                    ext_hash = digest(va, ext[:ext_len])
                    break
                except ValueError:
                    ext_len -= 1
        if not ext_hash:
            ext_len = size
        out.append((va, size, digest(va, code), ext_len, ext_hash))

    out.sort()
    CSV_PATH.parent.mkdir(exist_ok=True)
    with open(CSV_PATH, "w", newline="") as fh:
        w = csv.writer(fh, lineterminator="\n")
        w.writerow(["address", "size", "code", "extent", "extent_hash"])
        for va, size, code, ext_len, ext_hash in out:
            w.writerow([f"0x{va:08x}", size, code, ext_len, ext_hash])

    meta = {
        "format": 1,
        "build_hash": build_hash,
        "image_base": f"0x{image.image_base:08x}",
        "imports": {f"0x{va:08x}": name for va, name in sorted(image.imports().items())},
        "exports": {name: f"0x{va:08x}" for name, va in sorted(image.exports().items())},
    }
    META_PATH.write_text(json.dumps(meta, indent=1, sort_keys=True) + "\n", encoding="utf-8")
    return len(out)


class FingerprintImage:
    """Stands in for the exe's PEImage where the matcher only needs tables, plus
    hash lookups for the comparison itself."""

    is_fingerprint = True

    def __init__(self, csv_path=CSV_PATH, meta_path=META_PATH, eh_path=EH_PATH):
        if not Path(csv_path).exists():
            raise FileNotFoundError(f"{csv_path} not found; run `c5d fingerprint` on a machine with the game")
        meta = json.loads(Path(meta_path).read_text(encoding="utf-8"))
        self.build_hash = meta.get("build_hash")
        self.image_base = int(meta["image_base"], 16)
        self._imports = {int(k, 16): v for k, v in meta["imports"].items()}
        self._exports = {k: int(v, 16) for k, v in meta["exports"].items()}
        import eh
        self.eh = eh.load(eh_path)         # None: this module's funclets aren't checked yet
        if self.eh is not None and self.eh.get("build_hash") != self.build_hash:
            raise ValueError(f"{eh_path} was made from a different build than {meta_path}")
        self.funcs = {}
        with open(csv_path, newline="") as fh:
            for r in csv.DictReader(fh):
                self.funcs[int(r["address"], 16)] = (
                    int(r["size"]), r["code"], int(r["extent"]), r["extent_hash"])

    def imports(self):
        return self._imports

    def exports(self):
        return self._exports

    def read(self, va, size):
        raise ValueError("no exe in fingerprint mode (original bytes aren't available)")
