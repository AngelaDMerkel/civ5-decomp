# modules/mac: the macOS build

The Mac version of Civilization V: `Civilization V.app/Contents/MacOS/Civilization V`.
Same layout as the other modules.

## The binary

| | |
|---|---|
| Format | Mach-O, 64-bit, x86_64 (Aspyr's 64-bit port) |
| Compiler | Apple clang 10.0.0 (Xcode 10), libc++, macOS 10.14 SDK |
| Symbols | stripped except ~385 exported names |
| SHA-256 | `d56d6bfbc0ef517fcb7cbaff46c42d1bdfab809c084684045761bd9d85807ee9` |

The database and localization code are linked into this binary, so there are no separate
Mac modules for them. Lua is linked in too and is out of scope. So are the other files in
the bundle: the `libCvGameCoreDLL_*.dylib` game cores (Firaxis released that source), the
`AppBundleExe` launcher, and the third-party dylibs.

## Verify your Steam install

You need Python 3.10 or newer and your own Steam copy of Civilization V for macOS.
Setup uses Python's standard library to read the executable. It works on Apple silicon
without Rosetta because it never launches the Intel game. Git is needed to clone the
repository. Apple supplies Git and the optional `otool` binary inspector through
`xcode-select --install`. [Python for macOS](https://www.python.org/downloads/macos/) ·
[Apple Command Line Tools](https://developer.apple.com/documentation/xcode/installing-the-command-line-tools/)

Run setup from the repository root on macOS.

```sh
python3 tools/c5d.py setup
```

Setup searches the default Steam library and additional libraries registered with
Steam. It computes a whole-file SHA-256 and prints the matching digest on success.
It saves the folder containing the app as `mac_game_dir` in the git-ignored
`config.local.json`. To select another install, pass the folder containing the app.

```sh
python3 tools/c5d.py --module mac setup --game "/Volumes/Games/steamapps/common/Sid Meier's Civilization V"
```

A different hash produces a failed check and shows both digests. Verify the game
files in Steam and rerun setup.
The compiler and SDK in the table above identify Aspyr's original build.

## Build the first function queue

Install Apple's Command Line Tools for `clang++`. From the checkout, set up a Python
environment for LIEF (Mach-O parsing) and Capstone (x86-64 disassembly).

```sh
python3 -m venv build/mac-venv
source build/mac-venv/bin/activate
python -m pip install -r requirements-mac.txt
python tools/c5d.py --module mac queue
```

The command checks the executable's SHA-256 and writes `build/mac/queue.csv` for
the server importer. Reviewed exports include the map and mod-data classes,
`FAutoArchive` and `CvAssertDlg`. An entry must have an unambiguous export, a Mach-O function
start and a straight-line body ending in a return. Calls, jumps, address-dependent
memory references and excluded library ranges are skipped. The entry size includes
the return and excludes trailing alignment NOPs.

## Function coordination

Mac tooling changes go through GitHub pull requests. Local setup runs without an account.
To reserve a Mac function once a maintainer imports the queue, sign in to the project
site with GitHub, accept the terms, and run the login command from the Account page.
[Account](https://civ5decomp.com/account) ·
[Contributor terms](https://civ5decomp.com/legal#terms)

```sh
python3 tools/c5d.py --module mac remote claim --n 1
python3 tools/c5d.py --module mac remote status
```

The claim prints an unslid virtual address and a worker ID. To give it back, run
`python3 tools/c5d.py --module mac remote release <address>` with the printed address.

To reserve a function **and** generate a local task bundle in one step, start with
`task next`. It uses the configured coordination server. Run the following from the
active Python environment, substituting the printed address for `<address>` and
the contributor's model ID or `hand` for `<model>`.

```sh
python tools/c5d.py --module mac --worker w1 task next --n 1 --model <model>
# Read build/mac/tasks/<address>/TASK.md, then write the C++ and symbol file.
python tools/c5d.py --module mac --worker w1 match --addr <address> -v
python tools/c5d.py --module mac --worker w1 remote report <address> --model <model>
```

The matcher cross-compiles the C++ to an Intel Mach-O object with Clang. It requires
the expected exported symbol and compares the whole function body byte-for-byte
against the verified executable. Objects with text relocations or additional functions
are rejected. Current Clang can reproduce some leaves from the older Aspyr toolchain.
The task bundle and object code stay local.

### Importing a Mac queue

After deploying the server changes, a maintainer can import a reviewed CSV of Mac
function metadata. From the deployed checkout with `C5D_DB` pointing at the service
database, preview the import and then apply it.

```sh
python3 server/manage.py import --module mac --queue /path/to/queue.csv --dry-run
python3 server/manage.py import --module mac --queue /path/to/queue.csv
```

The importer reads `entry,size,name,conv,depth,cluster,pending_callees`. Addresses
use hexadecimal virtual addresses from the pinned Steam executable on disk.
`pending_callees` of zero marks a function ready to claim. The first import adds
the Mac module to the current dashboard. Re-importing refreshes queue metadata and
preserves active claims. To verify reports from the merged source, run the unfiltered
`python tools/c5d.py --module mac match` on a machine with the pinned game, then
provide its `build/mac/status.csv` to the maintainer for
`python3 server/manage.py verify --module mac --status /path/to/status.csv`.

## Getting it without a Mac

At SteamCMD's `Steam>` prompt, with an account that owns the game:

```
@sSteamCmdForcePlatformType macos
force_install_dir D:\civ5-mac
login <user>
app_update 8930 validate
```

Use a folder of its own outside the repo. Never commit the binary or anything derived
from it.

## Headers

`include/` is written for 32-bit MSVC. This build is 64-bit clang with libc++, so most
class layouts differ (8-byte pointers, 4-byte `wchar_t`, Itanium vtables, different `std::`
sizes). Mac-only declarations go in `modules/mac/include/`.
