"""tools/families.py: ranking ready functions by closeness to matched code."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
import families  # noqa: E402


def row(a, size, regs=""):
    return {"entry": f"0x{a:08x}", "size": str(size), "entry_regs": regs}


def test_rare_shared_ref_beats_common_and_size():
    matched = {1, 2, 3}
    refs = {1: {"bind", "memcpy"}, 2: {"memcpy"}, 3: {"memcpy"},
            10: {"memcpy", "own10"}, 11: {"bind", "own11"}, 12: set()}
    out = families.rank([row(10, 50), row(11, 300), row(12, 20)], matched, refs)
    assert [int(r["entry"], 16) for r, *_ in out] == [11, 10, 12]
    assert out[0][3] == 1 and "like 0x00000001" in out[0][2]
    assert out[2][1] == 0                           # no score: falls back to size order


def test_class_neighbor_and_entry_regs():
    matched = {5}
    out = families.rank([row(20, 100), row(21, 100), row(22, 10, regs="esi")], matched, {},
                        classes_of=lambda a: ["C"] if a == 20 else [],
                        class_matched=lambda c: True,
                        neighbors=lambda a: [5] if a == 21 else [])
    assert [int(r["entry"], 16) for r, *_ in out] == [20, 21, 22]
    assert out[1][2] == "next to 0x00000005"
    assert out[2][2] == "regs on entry" and out[2][1] < 0


class FakeImage:
    def __init__(self, data):
        self.data = data

    def read(self, va, size):
        return self.data[va:va + size]


def test_import_refs_finds_iat_slots():
    code = b"\x90\xff\x15" + (0x939054).to_bytes(4, "little") + b"\x8b\x3d" + (0x939074).to_bytes(4, "little")
    img = FakeImage(code)
    assert families.import_refs(img, 0, len(code), {0x939054, 0x939074, 0x939999}) == {0x939054, 0x939074}
