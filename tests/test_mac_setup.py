"""Mac setup verifies a synthetic Steam install without any game or toolchain files."""
import hashlib
import json
import sys
from argparse import Namespace
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import config
import setup_env


@pytest.fixture
def mac_install(tmp_path, monkeypatch):
    shared = json.loads(config.SHARED.read_text())
    spec = shared["modules"]["mac"]
    spec["sha256"] = hashlib.sha256(b"test executable").hexdigest()
    monkeypatch.setattr(config, "SHARED", tmp_path / "config.json")
    config.SHARED.write_text(json.dumps(shared))
    monkeypatch.setattr(config, "LOCAL", tmp_path / "config.local.json")
    config.save_local({"game_dir": "windows-install"})
    monkeypatch.setattr(setup_env, "HOME", tmp_path)
    monkeypatch.delenv("C5D_MODULE", raising=False)
    monkeypatch.delenv("C5D_BUILD", raising=False)
    return Path(spec["file"])


@pytest.mark.parametrize("external", [False, True])
def test_mac_setup_discovers_steam_libraries(tmp_path, monkeypatch, mac_install, external):
    monkeypatch.setattr(sys, "platform", "darwin")
    steam = tmp_path / "Library" / "Application Support" / "Steam"
    library = tmp_path / "Second Library" if external else steam
    if external:
        steamapps = steam / "steamapps"
        steamapps.mkdir(parents=True)
        (steamapps / "libraryfolders.vdf").write_text(f'"path" "{library.as_posix()}"')
    folder = library / "steamapps" / "common" / setup_env.GAME_FOLDER
    exe = folder / mac_install
    exe.parent.mkdir(parents=True)
    exe.write_bytes(b"test executable")

    assert setup_env.run(Namespace(game=None, no_install=False)) == 0
    assert config.load("mac")["game_dir"] == folder.resolve().as_posix()
    assert config.load("exe")["game_dir"] == "windows-install"


def test_mac_setup_checks_explicit_and_saved_folders(tmp_path, monkeypatch, mac_install, capsys):
    monkeypatch.setenv("C5D_MODULE", "mac")
    folder = tmp_path / "Custom Install"
    exe = folder / mac_install
    exe.parent.mkdir(parents=True)
    exe.write_bytes(b"test executable")
    args = Namespace(game=str(folder), no_install=False)
    assert setup_env.run(args) == 0
    saved = config.LOCAL.read_bytes()
    assert setup_env.run(Namespace(game=None, no_install=False)) == 0

    # An explicit path wins even when a valid saved install exists.
    args.game = str(tmp_path / "Missing")
    assert setup_env.run(args) == 1
    assert "could not verify" in capsys.readouterr().out
    args.game = str(folder)
    exe.write_bytes(b"another build")
    assert setup_env.run(args) == 1
    assert hashlib.sha256(b"another build").hexdigest() in capsys.readouterr().out
    assert config.LOCAL.read_bytes() == saved
