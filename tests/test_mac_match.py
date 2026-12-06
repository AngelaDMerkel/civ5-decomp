"""Mach-O matching must compare both instructions and the targets of references."""
import csv
import hashlib
import os
import struct
import sys
from pathlib import Path
from types import SimpleNamespace

import pytest

pytest.importorskip("lief")
ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import mac_match as mac


def test_reference_roundtrip_and_build_identity(tmp_path):
    path = tmp_path / "refs.csv"
    build = "12" * 32
    digest = mac.body_digest(build, 0x100003000, b"test")
    assert digest != mac.body_digest(build, 0x100004000, b"test")
    assert digest != mac.body_digest("34" * 32, 0x100003000, b"test")
    literal = {hashlib.sha256(b"x" * 16).hexdigest(): 0x100101020}
    mac.write_references(path, build, {0x100003000: mac.Reference("_example", 4, digest, literal, b"test")})
    assert mac.read_references(path, build) == {0x100003000: mac.Reference("_example", 4, digest, literal)}
    with pytest.raises(ValueError, match="wrong build"):
        mac.read_references(path, "34" * 32)


def test_report_recheck_requires_a_status_file(tmp_path, monkeypatch):
    import subprocess
    import tasks
    monkeypatch.setenv("C5D_MODULE", "mac")
    monkeypatch.setattr(subprocess, "run", lambda *args, **kwargs:
                        SimpleNamespace(stdout="MATCH _x @0x100004000", stderr="", returncode=1))
    status, _ = tasks.check_many(SimpleNamespace(root=tmp_path), [0x100004000])
    assert status == {0x100004000: "NONE"}


def relocation(code, offset, kind, index, external):
    text = SimpleNamespace(content=code, virtual_address=0, numberof_relocations=1, relocation_offset=0)
    record = struct.pack("<II", offset, index | 1 << 24 | 2 << 25 | int(external) << 27 | kind << 28)
    return text, record


def test_external_reference_keeps_target_and_checks_kind():
    address, target = 0x100000000, 0x100005000
    text, record = relocation(bytes.fromhex("488b0500000000c3"), 3, 3, 0, True)
    image = SimpleNamespace(symbols=[SimpleNamespace(name="_state")], sections=[text])
    result = mac.relocated_text(image, record, text, address, {"_state": target}, {})
    assert result == b"\x48\x8d\x05" + struct.pack("<i", target - address - 7) + b"\xc3"
    other = mac.relocated_text(image, record, text, address, {"_state": target + 4}, {})
    assert mac.body_digest("00" * 32, address, result) != mac.body_digest("00" * 32, address, other)
    with pytest.raises(ValueError, match="unmapped"):
        mac.relocated_text(image, record, text, address, {}, {})
    text, bad = relocation(bytes.fromhex("488b0500000000c3"), 4, 3, 0, True)
    with pytest.raises(ValueError, match="unsupported text relocation"):
        mac.relocated_text(image, bad, text, address, {"_state": target}, {})


def test_internal_literal_needs_exact_value_and_address():
    # Synthetic MOVDQA and an object-local aligned literal section.
    address, target = 0x100002000, 0x100003080
    text, record = relocation(bytes.fromhex("660f6f0508000000c3"), 4, 1, 2, False)
    literal = SimpleNamespace(name="__literal16", segment_name="__TEXT", content=b"x" * 16,
                              virtual_address=16, size=16)
    image = SimpleNamespace(sections=[text, literal], symbols=[])
    targets = {hashlib.sha256(literal.content).hexdigest(): target}
    result = mac.relocated_text(image, record, text, address, {}, targets)
    assert result == bytes.fromhex("660f6f05") + struct.pack("<i", target - address - 8) + b"\xc3"
    literal.content = b"y" * 16
    with pytest.raises(ValueError, match="no unique verified target"):
        mac.relocated_text(image, record, text, address, {}, targets)


@pytest.mark.skipif(sys.platform != "darwin", reason="uses the Intel Darwin compiler")
def test_identical_body_wrong_sdk_signature_is_rejected(tmp_path):
    root = Path(os.environ.get("C5D_MAC_LLVM", ROOT / "build/mac/llvm-7.0.0"))
    if not (root / "bin/clang++").is_file():
        pytest.skip("install the pinned compiler to exercise the native comparison")
    source = tmp_path / "test.cpp"
    source.write_text("class Example { public: void save(int) const; };\nvoid Example::save(int) const {}\n")
    addr = 0x100004000
    ref = mac.Reference("__ZN7Example4saveEv", 6, "", {})
    with pytest.raises(ValueError, match="expected linkage name"):
        mac.compiled_body(source, tmp_path, addr, {"__ZNK7Example4saveEi": addr}, ref, mac.compiler_command())


def test_manifest_covers_every_submitted_source():
    module = ROOT / "modules/mac"
    sources = {mac.source_address(p) for p in (module / "src").rglob("*.cpp")}
    with (module / "data/mac-body-hashes.csv").open(newline="") as fh:
        refs = list(csv.DictReader(fh))
    assert len(refs) == len(sources) and {int(r["address"], 16) for r in refs} == sources
    assert all(len(r["body_sha256"]) == 64 and int(r["size"]) > 0 for r in refs)


@pytest.mark.skipif(sys.platform != "darwin", reason="links an independently compiled Mach-O fixture")
def test_game_and_game_free_cli_agree(tmp_path):
    import json
    import shutil
    import subprocess

    toolchain = Path(os.environ.get("C5D_MAC_LLVM", ROOT / "build/mac/llvm-7.0.0"))
    if not (toolchain / "bin/clang++").is_file():
        pytest.skip("install the pinned compiler to verify both modes")
    env = {**os.environ, "C5D_MAC_LLVM": str(toolchain)}
    shutil.copytree(ROOT / "tools", tmp_path / "tools", ignore=shutil.ignore_patterns("__pycache__"))
    code = "class CvFixture { public: int get() const; int field; };\nint CvFixture::get() const { return field + 3; }\n"
    fixture = tmp_path / "fixture.cpp"
    fixture.write_text(code + "int main() { return 0; }\n")
    obj = tmp_path / "fixture.o"
    subprocess.run([*mac.compiler_command(), "-c", str(fixture), "-o", str(obj)], check=True)
    exe = tmp_path / "test-game"
    subprocess.run(["clang++", "-target", "x86_64-apple-macos10.11.6", "-Wl,-export_dynamic",
                    str(obj), "-o", str(exe)], check=True)
    cfg = json.loads((ROOT / "config.json").read_text())
    cfg["modules"]["mac"].update(file=exe.name, sha256=hashlib.sha256(exe.read_bytes()).hexdigest())
    (tmp_path / "config.json").write_text(json.dumps(cfg))
    local = tmp_path / "config.local.json"
    local.write_text(json.dumps({"mac_game_dir": str(tmp_path)}))
    image = mac.lief.parse(exe)
    symbol = "__ZNK9CvFixture3getEv"
    addr = next(s.value for s in image.exported_symbols if s.name == symbol)
    module = tmp_path / "modules/mac"
    source = module / "src/auto" / f"f_{addr:x}.cpp"
    symbols = module / "symbols/auto" / f"f_{addr:x}.txt"
    for path in (source, symbols):
        path.parent.mkdir(parents=True)
    source.write_text(code)
    symbols.write_text(f"{addr:#x} {symbol}\n")

    def run(*args, ok=True):
        r = subprocess.run([sys.executable, "tools/c5d.py", "--module", "mac", *args], cwd=tmp_path,
                           env=env, capture_output=True, text=True)
        assert (r.returncode == 0) == ok, r.stdout + r.stderr
        return r.stdout + r.stderr

    assert "MATCH " in run("match", "--addr", hex(addr))
    run("fingerprint")
    exe.unlink()
    local.unlink()
    assert "MATCH " in run("match", "--fingerprints")
    assert "Cannot read Mac executable" in run("match", "--addr", hex(addr), ok=False)
    source.write_text(code.replace("field + 3", "field + 4"))
    assert "DIFF " in run("match", "--fingerprints", ok=False)
