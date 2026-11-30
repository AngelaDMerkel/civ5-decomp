"""Statically linked libraries (modules/<id>/libs/*/lib.json, tools/libbuild.py): the spec is
complete and the vendored source is still the vendor's, byte for byte."""
import hashlib
import json
import struct
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

SPECS = sorted(ROOT.glob("modules/*/libs/*/lib.json"))


@pytest.mark.parametrize("spec_path", SPECS, ids=lambda p: f"{p.parts[-4]}/{p.parts[-2]}")
def test_spec_is_complete(spec_path):
    spec = json.loads(spec_path.read_text())
    cfg = json.loads((ROOT / "config.json").read_text())
    assert spec["compiler"] in cfg["compilers"]
    src = ROOT / spec["source"]
    assert src.is_dir()
    missing = [f for f in spec["files"] if not (src / f).is_file()]
    assert not missing, f"files not in {spec['source']}: {missing[:5]}"
    missing = [s for s in spec["copy"].values() if not (src / s).is_file()]
    assert not missing, f"copy sources not in {spec['source']}: {missing[:5]}"
    stems = [Path(f).stem for f in spec["files"]]
    assert len(stems) == len(set(stems)), "two files share an object name"
    lo, hi = (int(x, 16) for x in spec["range"])
    assert lo < hi


@pytest.mark.parametrize("spec_path", SPECS, ids=lambda p: f"{p.parts[-4]}/{p.parts[-2]}")
def test_vendored_source_is_unaltered(spec_path):
    spec = json.loads(spec_path.read_text())
    src = ROOT / spec["source"]
    up = json.loads((src / "UPSTREAM.json").read_text())
    listed = {**up["kept"], **{p: g["sha256"] for p, g in up["generated"].items()}}
    on_disk = {p.relative_to(src).as_posix() for p in src.rglob("*") if p.is_file()} - {"UPSTREAM.json"}
    assert on_disk == set(listed), f"not in UPSTREAM.json: {sorted(on_disk - set(listed))[:5]}; " \
                                   f"missing: {sorted(set(listed) - on_disk)[:5]}"
    # git may check text files out with CRLF; the vendor's files have LF
    changed = [p for p, h in listed.items()
               if hashlib.sha256((src / p).read_bytes().replace(b"\r\n", b"\n")).hexdigest() != h]
    assert not changed, f"differ from the vendor's file (or its recorded generated version): {changed[:5]}"
    for p, g in up["generated"].items():
        assert g["by"] and g["from"], f"{p}: say what generated it"


def test_target_of_relocated_fields():
    import libbuild

    class Image:
        def __init__(self, mem):
            self.mem = mem

        def read(self, va, n):
            return self.mem[va:va + n]

    # call rel32 at 0x10: field 0x20 -> target 0x10 + 4 + 0x20; data dir32 at 0x30 = 0x1234
    mem = bytearray(0x40)
    struct.pack_into("<i", mem, 0x10, 0x20)
    struct.pack_into("<I", mem, 0x30, 0x1234)
    code = bytes(0x40)
    assert libbuild._target(Image(bytes(mem)), 0, 0x10, libbuild.REL32, code) == 0x34
    assert libbuild._target(Image(bytes(mem)), 0, 0x30, libbuild.DIR32, code) == 0x1234
    assert libbuild._target(Image(bytes(mem)), 0, 0x30, 0x07, code) is None
