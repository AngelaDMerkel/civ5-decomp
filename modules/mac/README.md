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
The compiler and SDK in the table above identify Aspyr's original build. Function
analysis, compilation and byte matching for this module are future work.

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
Mac claims reserve work on the server. Generating a local task bundle and reporting
a verified match still require Mac tooling under development.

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
preserves active claims. The Mac queue generator is a follow-up.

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
