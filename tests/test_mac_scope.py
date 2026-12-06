"""Mac scope evidence and queue boundaries, using synthetic code and metadata."""
import csv
import struct
import sys
from pathlib import Path
from types import SimpleNamespace

import capstone
import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import mac_scope


def section(address, data):
    return SimpleNamespace(virtual_address=address, size=len(data), offset=0, content=data)


def decoder():
    return capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)


def test_scope_precedence_and_unreviewed_entries():
    base = 0x100002200
    address = lambda i: base + i * 16
    text = section(base, (b"\x31\xc0\xc3" + b"\x90" * 13) * 5)
    names = ["__ZNK7ModType13GetFieldCountEv", "_lua_gettop", "_unknown",
             "__ZN8Database7Results4StepEv"]
    image = SimpleNamespace(
        get_section=lambda seg, sec: text if (seg, sec) == ("__TEXT", "__text") else None,
        function_starts=SimpleNamespace(functions=[i * 16 for i in range(5)]),
        imagebase=base, data_in_code=None,
        exported_symbols=[SimpleNamespace(value=address(i), name=n) for i, n in enumerate(names)],
    )
    overrides = [(address(3), address(4), "library"), (address(4), address(5), "game")]
    rows = mac_scope.scope_rows(image, overrides, decoder())
    assert [(r["scope"], r["evidence"]) for r in rows] == [
        ("game", "export"), ("excluded", "library_export"), ("unreviewed", ""),
        ("excluded", "override"), ("game", "override")]
    assert rows[0]["body_size"] == 3 and rows[0]["pending_callees"] == 0
    assert rows[2]["body_size"] is None


def test_vtable_slots_drop_mixed_owners_and_record_slot():
    base = 0x2000
    game, lib = base, base + 16
    names = {0x3000: b"12CvGameScreen\0", 0x3100: b"N6icu_446WidgetE\0"}
    rtti = "__ZTVN10__cxxabiv117__class_type_infoE"
    binds = [SimpleNamespace(address=p, has_symbol=True, symbol=SimpleNamespace(name=rtti), addend=16)
             for p in (game, lib)]
    pure_slot = 7
    binds.append(SimpleNamespace(address=base + pure_slot * 8, has_symbol=True,
                                 symbol=SimpleNamespace(name="___cxa_pure_virtual"), addend=0))
    words = (0, 0x3000, 0, 0x3100, 0, game, 0x4000, 0, 0x4010, 0, lib, 0x4010, 0x4020)
    data = section(base, struct.pack(f"<{len(words)}Q", *words))
    image = SimpleNamespace(get_section=lambda *args: data, bindings=binds,
                            get_content_from_virtual_address=lambda p, n: names[p])
    slots = mac_scope.vtable_slots(image, {0x4000, 0x4010, 0x4020})
    assert slots == {0x4000: ("game", "12CvGameScreen vtable 0x2030 slot 0"),
                     0x4020: ("excluded", "N6icu_446WidgetE vtable 0x2058 slot 1")}


def test_game_string_reference_needs_an_instruction_boundary():
    base, string = 0x100002200, 0x100120000
    # One RIP-relative LEA is executable. The other occurs inside a movabs immediate.
    def lea(pc):
        return b"\x48\x8d\x05" + struct.pack("<i", string - pc - 7)
    first = lea(base) + b"\xc3"
    second = b"\x48\xb8" + lea(base + len(first) + 2) + b"\x00\xc3"
    text = section(base, first + second)
    cstrings = section(string, b"TXT_KEY_FIXTURE_ONLY\0")
    image = SimpleNamespace(get_section=lambda *args: cstrings)
    entries = [base, base + len(first)]
    refs = mac_scope.game_string_refs(image, text, text.content, entries,
                                      dict(zip(entries, [entries[1], base + text.size])), decoder())
    assert list(refs) == [base] and refs[base][0:2] == ("game", "game_identifier")


@pytest.mark.parametrize("bytes_hex, want", [
    ("31c0c39090", (3, True)),        # return followed by alignment
    ("750231c0c3", (5, True)),        # two paths to the same return
    ("e800000000c3", (6, False)),     # call targets require dependency review
    ("e920000000", (5, False)),       # tail transfer to another recorded start
    ("e921000000", None),             # external target of unknown ownership
    ("ffe0", None),                  # computed jump
    ("eb01b801000000c3", None),       # jump into an instruction
    ("c3b801000000c3", None),         # unexplained code after return
    ("9090", None),                  # falls into the next start
    ("c30f", None),                  # incomplete decode
])
def test_queue_requires_a_contiguous_measured_body(bytes_hex, want):
    data = bytes.fromhex(bytes_hex)
    instructions = list(decoder().disasm_lite(data, 0x2000))
    assert mac_scope.measured_body(instructions, len(data), {0x2025}) == want


def test_sdk_queue_names_validate_slot_and_unique_identity(tmp_path):
    path = tmp_path / "sdk_vtables.csv"
    memory = {0x3010: struct.pack("<Q", 0x4200)}
    image = SimpleNamespace(get_content_from_virtual_address=lambda va, size: memory.get(va, b""))
    header = "address,name,source\n"
    row = "0x4200,Fixture::Foo,sdk:IFixture[2]@0x3000\n"
    assert mac_scope.sdk_queue_names(path, image) == {}
    path.write_text(header + row)
    assert mac_scope.sdk_queue_names(path, image) == {0x4200: "Fixture::Foo"}
    path.write_text(header + row.replace("[2]", "[3]"))
    with pytest.raises(ValueError, match="does not point to"):
        mac_scope.sdk_queue_names(path, image)
    path.write_text(header + row + row.replace("::Foo", "::Bar"))
    with pytest.raises(ValueError, match="conflicting names"):
        mac_scope.sdk_queue_names(path, image)


def test_shared_queue_is_the_measured_in_scope_subset():
    data = ROOT / "modules/mac/data"
    with (data / "in-scope.csv").open(newline="") as fh:
        catalog = list(csv.DictReader(fh))
    with (data / "mac-queue.csv").open(newline="") as fh:
        queue = list(csv.DictReader(fh))
    assert [int(r["entry"], 16) for r in catalog] == sorted({int(r["entry"], 16) for r in catalog})
    assert all(r["scope"] == "game" and r["evidence"] and r["detail"] for r in catalog)
    measured = [(r["entry"], r["body_size"], r["pending_callees"]) for r in catalog if r["body_size"]]
    assert [(r["entry"], r["size"], r["pending_callees"]) for r in queue] == measured
    assert queue and all(int(r["size"]) > 0 and r["pending_callees"] in ("", "0") for r in queue)
    with (data.parent / "names/sdk_vtables.csv").open(newline="") as fh:
        names = {r["address"]: r["name"] for r in csv.DictReader(fh)}
    symbols = {r["entry"]: r["symbol"] for r in catalog}
    for r in queue:
        assert r["name"] == (symbols[r["entry"]] or names.get(r["entry"]) or f"FUN_{r['entry'][2:]}")


@pytest.mark.skipif(sys.platform != "darwin", reason="links a synthetic Mach-O with the macOS SDK")
def test_mac_scope_cli_from_a_pinned_executable(tmp_path):
    import hashlib
    import json
    import shutil
    import subprocess
    pytest.importorskip("lief")
    shutil.copytree(ROOT / "tools", tmp_path / "tools", ignore=shutil.ignore_patterns("__pycache__"))
    source = tmp_path / "fixture.cpp"
    source.write_text("class CvFixture { public: int value() const; int n; };\n"
                      "int CvFixture::value() const { return n; }\n"
                      'extern "C" int lua_gettop() { return 0; }\n'
                      "int main() { return 0; }\n")
    game = tmp_path / "test-game"
    subprocess.run(["clang++", "-target", "x86_64-apple-macos10.11.6", "-O2",
                    "-Wl,-export_dynamic", str(source), "-o", str(game)], check=True)
    cfg = json.loads((ROOT / "config.json").read_text())
    cfg["modules"]["mac"].update(file=game.name, sha256=hashlib.sha256(game.read_bytes()).hexdigest())
    (tmp_path / "config.json").write_text(json.dumps(cfg))
    (tmp_path / "config.local.json").write_text(json.dumps({"mac_game_dir": str(tmp_path)}))
    cmd = [sys.executable, "tools/c5d.py", "--module", "mac", "scope"]
    subprocess.run(cmd, cwd=tmp_path, check=True)
    out = tmp_path / "build/mac/inventory"
    with (out / "scope-audit.csv").open(newline="") as fh:
        rows = {r["symbol"]: r for r in csv.DictReader(fh)}
    assert rows["_lua_gettop"]["scope"] == "excluded"
    assert rows["_main"]["scope"] == "unreviewed"
    with (out / "mac-queue.csv").open(newline="") as fh:
        [row] = csv.DictReader(fh)
    assert row["name"] == "__ZNK9CvFixture5valueEv" and row["pending_callees"] == "0"
    game.write_bytes(game.read_bytes() + b"changed")
    failed = subprocess.run(cmd, cwd=tmp_path, capture_output=True, text=True)
    assert failed.returncode and "SHA-256 differs" in failed.stderr
