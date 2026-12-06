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

## Which functions are in scope?

The [in-scope inventory](data/in-scope.csv) lists **1,363** distinct function entries
in the pinned executable. Every row gives its unslid address and the evidence for
including it. A blank symbol means the original name is unknown. The inventory
includes functions with branches and calls as well as simple getters.

| Evidence in the executable | Entries |
|---|---:|
| Primary virtual-table slot for a recognized game class | 1,026 |
| Named export belonging to a reviewed game owner or API | 278 |
| Instruction referencing a Firaxis source file | 38 |
| Instruction referencing a Civ-specific identifier | 21 |

A virtual-table entry identifies a class that uses the function. It can inherit
the method from another game class. The generator omits ambiguous slots shared
with unrecognized owners. Firaxis wrappers for libraries can be in scope even
when the underlying library implementation is excluded.

The Mach-O function-start table records **32,933** entries in the code section.
This pass explicitly excludes **861** and leaves **30,709** unreviewed. The latter
include stripped game and library functions whose ownership still needs evidence.
New ownership rules or documented ranges in `scope_overrides.txt` can expand coverage.

### Reproduce the inventory

Run these commands from the checkout using the Steam build verified by setup.

```sh
python3 -m venv build/mac-scope-venv
source build/mac-scope-venv/bin/activate
python -m pip install -r requirements-mac.txt
python tools/c5d.py --module mac setup
python tools/c5d.py --module mac scope
diff modules/mac/data/in-scope.csv build/mac/inventory/in-scope.csv
diff modules/mac/data/mac-queue.csv build/mac/inventory/mac-queue.csv
```

`build/mac/inventory/scope-audit.csv` also lists the excluded and unreviewed
entries for local investigation. The generator checks the whole-file SHA-256.
The published snapshot was generated with LIEF 0.17.6 and Capstone 5.0.9.
Scope updates can publish the two reviewed metadata CSVs under `modules/mac/data/`.
Keep the executable, game bytes, disassembly and local analysis dumps out of Git.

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
Mac claims reserve work on the server. The matcher currently supports measured,
call-free functions identified by an export or a reviewed SDK virtual-table slot.

### Match and report a Mac function

Activate the Python environment above and install the matching compiler once per
checkout. The installer checks LLVM's archive digest and extracts the Intel
compiler and libc++ headers under the git-ignored build directory. Running this
Intel compiler on Apple silicon requires Rosetta. Xcode Command Line Tools
supply the macOS SDK.

```sh
bash .github/ci/mac_compiler.sh build/mac/llvm-7.0.0
```

Use the address returned by your reservation. Write the method under
`modules/mac/src/auto/`, put its Mac linkage name and address in the paired
`symbols/auto/` file, and record any referenced game symbols there too.

```sh
python tools/c5d.py --module mac --worker w1 match --addr <address> -v
python tools/c5d.py --module mac --worker w1 remote report <address> --model <model> --tries <attempts>
```

The checked profile uses stock LLVM 7.0.0, its libc++ headers, the x86-64
macOS 10.11.6 target, `-O3 -march=nehalem -fno-omit-frame-pointer`. It reproduced
the submitted functions using a single configuration. Partial class declarations
describe the members used by those functions. The SDK slot and exact linkage
name identify a stripped method; return types also need ABI review.

Local comparison checks the complete body against the pinned executable. The
matcher resolves supported RIP-relative references to mapped original symbols.
Compiler-generated 16-byte constants must match a unique original literal at its
referenced address. Unsupported relocations fail verification.

After adding source, generate the reference hashes from your own verified game.
Reviewers with the game can repeat the first two commands independently.

```sh
python tools/c5d.py --module mac match
python tools/c5d.py --module mac fingerprint
python tools/c5d.py --module mac match --fingerprints --status-out build/mac/status.csv
```

The Mac verification workflow recompiles the C++ and compares it with
`data/mac-body-hashes.csv` on PRs. On upstream `main`, a successful build
submits the status CSV to the claim service using the repository's existing
`C5D_ADMIN_TOKEN`. The dashboard shows contributor reports as pending until
that verification runs.

### Importing a Mac queue

After this data revision is deployed, the maintainer can import the
[reservation queue](data/mac-queue.csv) from the checkout on the production host.
The import file contains **802** in-scope functions with measured contiguous
bodies. The generator follows direct branches within the recorded extent and
omits trailing alignment NOPs. The other **561** entries stay in the inventory
pending size review.

Run these commands on the site host using the working directory, service user
and database configured for civ5decomp.com. The paths below match the supplied
systemd unit.

```sh
cd /opt/civ5-decomp
sudo -u c5d env C5D_DB=/var/lib/c5d/c5d.sqlite python3 server/manage.py import --module mac --queue modules/mac/data/mac-queue.csv --dry-run
sudo -u c5d env C5D_DB=/var/lib/c5d/c5d.sqlite python3 server/manage.py import --module mac --queue modules/mac/data/mac-queue.csv
```

The importer reads `entry,size,name,conv,depth,cluster,pending_callees`. Addresses
use hexadecimal virtual addresses from the pinned Steam executable on disk.
`pending_callees` is zero for **232** measured bodies with no calls or outgoing
branches. A blank value means dependencies still need review. Their addresses
can be requested explicitly, while `remote claim --n 1` selects ready work.
Depth zero and singleton clusters are the starting values until a Mac call graph
is available. Readiness describes dependencies. Compiler support and verified
match status are tracked separately. Apply reviewed match results from merged
source when available to avoid reissuing completed work.

Once import succeeds, check that `modules.mac` appears in the current
[public dashboard data](https://civ5decomp.com/api/stats). Contributors can
then reserve through their own accounts. Re-importing refreshes queue metadata
and preserves active claims and existing match status.

## Getting it without a Mac

At SteamCMD's `Steam>` prompt, with an account that owns the game:

```
@sSteamCmdForcePlatformType macos
force_install_dir D:\civ5-mac
login <user>
app_update 8930 validate
```

Keep the game installation outside the repo. Only scoped function metadata belongs
in the shared inventory.

## Headers

`include/` is written for 32-bit MSVC. This build is 64-bit clang with libc++, so most
class layouts differ (8-byte pointers, 4-byte `wchar_t`, Itanium vtables, different `std::`
sizes). Mac-only declarations go in `modules/mac/include/`.
