"""Rank ready functions by how close they are to matched code (`task next --order family`).

A function scores for each thing it shares with matched functions:
  refs       the share of its callees and imports that matched functions also use,
             weighted so rare ones (Database::Results::Bind) count far more than
             common ones (memcpy); a share, so big functions don't win by size
  class      a virtual member or constructor of a class that has matched members
  neighbor   the function just before or after it is matched (same source file, likely)
Functions that read registers on entry (LTCG custom conventions) go last: they rarely
match until their callers do. Ties, and functions with no score, keep size order.
"""
import math
from collections import defaultdict

W_REFS = 6.0                 # all of a function's refs shared with matched code
W_CLASS = 3.0
W_NEIGHBOR = 2.0
SIBLING_REF_LIMIT = 200      # refs used by more functions than this don't name siblings


def import_refs(image, addr, size, iat):
    """IAT slots referenced by the function's bytes (call/mov/jmp through [slot])."""
    data = image.read(addr, size)
    out = set()
    for hi in {va >> 16 for va in iat}:
        pat = bytes((hi & 0xFF, hi >> 8))
        i = data.find(pat, 2)
        while i != -1:
            va = int.from_bytes(data[i - 2:i + 2], "little")
            if va in iat:
                out.add(va)
            i = data.find(pat, i + 1)
    return out


def rank(cands, matched, refs_of, classes_of=None, class_matched=None, neighbors=None):
    """Order candidate queue rows; -> [(row, score, reason, sibling or None)], best first.

    cands       queue rows (dicts with entry, size, entry_regs), already filtered
    matched     set of matched addresses
    refs_of     {addr: set of refs}, ideally for every function (rarity is counted over it)
    classes_of  addr -> iterable of class keys (optional)
    class_matched  class key -> True if it has a matched member (optional)
    neighbors   addr -> (prev addr, next addr) (optional)
    """
    users = defaultdict(set)            # ref -> matched functions using it
    total = defaultdict(int)            # ref -> functions using it (all known)
    for a, refs in refs_of.items():
        for r in refs:
            total[r] += 1
            if a in matched:
                users[r].add(a)
    n = max(len(refs_of), 1)

    out = []
    for row in cands:
        a = int(row["entry"], 16)
        score, why, sib = 0.0, [], None
        per_sib = defaultdict(float)
        own = shared = 0.0
        for r in refs_of.get(a, ()):
            w = math.log(1 + n / max(total[r], 1))
            own += w
            if not users[r]:
                continue
            shared += w
            if total[r] <= SIBLING_REF_LIMIT:
                for s in users[r]:
                    per_sib[s] += w
        if own:
            score += W_REFS * shared / own
        if per_sib:
            sib = max(per_sib, key=lambda s: (per_sib[s], -s))
            why.append(f"like 0x{sib:08x}")
        if classes_of and class_matched and any(class_matched(c) for c in classes_of(a)):
            score += W_CLASS
            why.append("class")
        if neighbors:
            near = [b for b in neighbors(a) if b in matched]
            if near:
                score += W_NEIGHBOR
                why.append(f"next to 0x{near[0]:08x}")
        if row.get("entry_regs"):
            score = -1.0
            why, sib = ["regs on entry"], None
        out.append((row, score, ", ".join(why), sib))
    out.sort(key=lambda t: (-t[1], int(t[0]["size"]), int(t[0]["entry"], 16)))
    return out
