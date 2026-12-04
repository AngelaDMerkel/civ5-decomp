"""Match a small, independently compiled Mach-O fixture on the supported compiler host."""
import csv
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
pytest.importorskip("lief")
import mac_leaves


@pytest.mark.parametrize("assembly", [
    # Independently constructed x86 instruction sequences, never game bytes.
    "e800000000c3",          # call
    "eb00c3",                # jump
    "488b0500000000c3",      # RIP-relative data
    "488d048d00100000c3",    # displacement plus scaled index
    "c39055",                # another body after a return and padding
    "c30f",                  # undecodable trailing byte
])
def test_leaf_rejects_incomplete_or_address_dependent_code(assembly):
    assert mac_leaves.leaf_body(mac_leaves.decoder(), bytes.fromhex(assembly), 0) is None


def test_scaled_index_lea_is_register_arithmetic():
    code = bytes.fromhex("488d048d00000000c3")  # four times an input, then return
    assert mac_leaves.leaf_body(mac_leaves.decoder(), code, 0) == code


@pytest.mark.skipif(sys.platform != "darwin", reason="links a synthetic executable with the Mac SDK")
def test_mac_queue_bundle_and_full_byte_match(tmp_path):
    shutil.copytree(ROOT / "tools", tmp_path / "tools", ignore=shutil.ignore_patterns("__pycache__"))
    src = tmp_path / "example.cpp"
    method = "class ModType { public: int GetFieldCount() const; int count; };\n"
    method += "int ModType::GetFieldCount() const { return count + 3; }\n"
    src.write_text(method + "int main() { return 0; }\n")
    game = tmp_path / "test-game"
    subprocess.run(["clang++", "-target", "x86_64-apple-macos10.11.6", "-O2", "-fno-omit-frame-pointer",
                    "-Wl,-export_dynamic", str(src), "-o", str(game)], check=True)
    cfg = json.loads((ROOT / "config.json").read_text())
    cfg["modules"]["mac"].update(file=game.name, sha256=hashlib.sha256(game.read_bytes()).hexdigest())
    (tmp_path / "config.json").write_text(json.dumps(cfg))
    (tmp_path / "config.local.json").write_text(json.dumps({"mac_game_dir": str(tmp_path)}))

    def run(*argv, ok=True):
        r = subprocess.run([sys.executable, "tools/c5d.py", "--module", "mac", *argv],
                           cwd=tmp_path, capture_output=True, text=True)
        assert (r.returncode == 0) == ok, r.stdout + r.stderr
        return r.stdout + r.stderr

    run("queue")
    build = tmp_path / "build" / "mac"
    with (build / "queue.csv").open() as f:
        [row] = csv.DictReader(f)
    addr, symbol = row["entry"], row["name"]
    assert symbol == "__ZNK7ModType13GetFieldCountEv"
    run("task", "next", "--local", "--n", "1")
    bundle = build / "tasks" / addr[2:] / "TASK.md"
    assert symbol in bundle.read_text()
    module = tmp_path / "modules" / "mac"
    source = module / "src" / "auto" / f"f_{addr[2:]}.cpp"
    symbols = module / "symbols" / "auto" / f"f_{addr[2:]}.txt"
    source.parent.mkdir(parents=True)
    symbols.parent.mkdir(parents=True)
    source.write_text(method)
    symbols.write_text(f"{addr} {symbol}\n")
    assert f"MATCH {symbol} @{addr}" in run("match", "--addr", addr)
    source.write_text(method.replace("count + 3", "count + 4"))
    assert f"DIFF {symbol} @{addr}" in run("match", "--addr", addr, ok=False)
    source.write_text(method.replace("return count + 3;", "extern int external; return external;"))
    assert "relocation" in run("match", "--addr", addr, ok=False)
    source.write_text(method.replace("GetFieldCount", "OtherMethod"))
    assert "text definition" in run("match", "--addr", addr, ok=False)
    (module / "scope_overrides.txt").write_text(f"{addr} {hex(int(addr, 16) + 1)} library\n")
    assert "0 exported" in run("queue")
    game.write_bytes(game.read_bytes() + b"changed")
    assert "SHA-256 differs" in run("queue", ok=False)
