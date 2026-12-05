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

## Enable shared Mac reservations

**civ5decomp.com owns the shared queue.** The deploy workflow installs merged server
changes after tests pass. Adding reservable addresses is a separate database import.
Running `setup`, `queue`, or `server/dev.py` on a contributor's Mac only affects
that machine. [Mac reservation support in PR #8](https://github.com/JahsiasWhite/civ5-decomp/pull/8)

1. **Mac contributor — hand off the queue.** Generate `build/mac/queue.csv` using
   the instructions above. Give the site maintainer the reviewed CSV and the Git
   revision that generated it (`git rev-parse HEAD`), for example as an attachment
   on the coordination issue. The CSV contains addresses, sizes, symbol names and
   scheduling metadata. The maintainer can import it on Linux. The game stays on
   your Mac. To open
   a small first batch, keep the CSV header and just the rows available for others
   to take. Each row with `pending_callees` equal to zero is eligible for a claim.
2. **Site maintainer — import on the production host.** Put the CSV somewhere the
   `c5d` service user can read, such as `/var/lib/c5d/imports/mac-queue.csv`.
   Run the following on the host serving civ5decomp.com. These paths match the
   supplied systemd service. If the installation differs, use its working directory
   and its configured `C5D_DB` from `/etc/c5d.env`. Queue import requires access
   to the existing service database.

   ```sh
   cd /opt/civ5-decomp
   sudo -u c5d env C5D_DB=/var/lib/c5d/c5d.sqlite python3 server/manage.py import --module mac --queue /var/lib/c5d/imports/mac-queue.csv --dry-run
   sudo -u c5d env C5D_DB=/var/lib/c5d/c5d.sqlite python3 server/manage.py import --module mac --queue /var/lib/c5d/imports/mac-queue.csv
   ```

   Check the preview's row count before applying the second command. Importing into
   the existing database preserves active claims. Omitting `C5D_DB` uses the
   checkout's `server/data/c5d.sqlite`, which can make an import appear successful
   while the production dashboard stays empty.
3. **Anyone — confirm the queue is public.** The current dashboard shows a `mac`
   module after the first import. This read-only check prints its counts, including
   `functions` and `claimed`, without making a reservation.

   ```sh
   curl -fsS https://civ5decomp.com/api/stats | python3 -c 'import json,sys; print(json.load(sys.stdin)["modules"].get("mac", "No public Mac queue yet"))'
   ```

### Reserve a function on civ5decomp.com

Each contributor signs in with GitHub, accepts the contributor terms, and creates
their own token on the public Account page. From the checkout, run the login command
shown on that page. Its `--server` argument should be `https://civ5decomp.com`.
Then request one address from the public queue and confirm it appears under your
account. [Account and login command](https://civ5decomp.com/account)

```sh
python3 tools/c5d.py --module mac remote claim --n 1
python3 tools/c5d.py --module mac remote status
```

The service reserves that address for you for four hours. During that lease a second
contributor cannot claim it. The claim prints an unslid virtual address and a worker
ID. To give it back, run
`python3 tools/c5d.py --module mac remote release <address>` with the printed address.

When the local and public queues cover the same functions, `task next` can reserve a
function and generate a local task bundle in one step. Confirm the returned address
in `remote status` before starting shared work. Run the following from the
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

### Verify merged matches

After the C++ merges, run `python tools/c5d.py --module mac match` from the merged
revision on a machine with the pinned game. Give the resulting `build/mac/status.csv`
to the maintainer to apply with `server/manage.py verify --module mac --status /path/to/status.csv`
against the same production database. Local development claims and reports stay in
the development database.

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
