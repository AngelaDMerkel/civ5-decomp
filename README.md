# civ5-decomp

A byte-matching decompilation of *Sid Meier's Civilization V*, modelled on the approach
used by fnvdecomp. The three Windows targets cover binaries whose source Firaxis never
published. The project targets the November 2026 Steam build and keeps the November
2014 exe for reference. Each target has its own folder under `modules/`.

| Module | Binary | In scope |
|---|---|---|
| `exe` | `CivilizationV_DX11.exe`, the engine | everything but the C runtime and other libraries |
| `db` | `CvGameDatabaseWin32Final Release.dll`, the game database | Firaxis' code; not SQLite 3.7.17, which is compiled into it |
| `loc` | `CvLocalizationWin32Final Release.dll`, text and formatting | Firaxis' code; not ICU 4.4, which is compiled into it |
| `mac` | `Civilization V` inside the Aspyr Steam app | verified x86-64 executable and initial queue of exported game methods |

Matching commands work on the Windows exe unless given `--module db`/`loc` or an address such as
`db:0x10001234` (both DLLs load at `0x10000000`, so an address alone is ambiguous).

The gameplay DLL (`CvGameCore_Expansion2.dll`) is **not** in scope here:
Firaxis published its source in the Civ V SDK. Its headers are our
starting point for the exe <-> DLL interface classes. The SDK also has headers for the
database and localization DLLs, which we use for names and layouts.

Live progress, the leaderboard and contributor sign-up: **[civ5decomp.com](https://civ5decomp.com)**.

## High-level flow

1. **Claim, match and report** several functions (`c5d remote claim`, `c5d match`,
   `c5d remote report`). Each report frees that claim slot (max 25 at once, 4-hour lease
   each). The site now shows them as *reported*.
2. **Put them all in one PR.** Batching is fine, since every function has its own pair of
   files (`modules/<module>/src/auto/f_*.cpp`, `modules/<module>/symbols/auto/f_*.txt`) and they
   don't conflict. CI checks each one on the PR.
3. **Merge.** Verify runs on `main` and the site marks them *matched* within a few minutes.

Reported functions that aren't verified within 14 days go back to the pool, so don't let a
batch sit unmerged.

**Credit:** pass `--model` when you claim (`task next`, `agent`, `remote claim`; or set
`"model"` in `config.local.json`). The server keeps it on the claim. A reported function is
credited to the report's `--model`, or the claim's if the report has none. If a function is
merged while you still hold its claim, verify credits it to you and the claim's model and
closes the claim. A function nobody claimed or reported (committed directly) shows as
`unspecified`. Don't put credit lines in source files.

## Ground rules

- **Never commit game files.** That means no exe, dll, machine code,
  disassembly dumps, Ghidra databases or assets. Only hand-written source,
  headers and tooling go in git. `.gitignore` enforces most of this.
- Everyone works from their own legally owned copy of the game.

**New contributors: start with [CONTRIBUTING.md](CONTRIBUTING.md)** (tools to install, then
`python tools/c5d.py setup`).

## Target

| | CivilizationV_DX11.exe | CvGameDatabase DLL | CvLocalization DLL |
|---|---|---|---|
| Linker | MSVC 9.0 (Visual C++ 2008) | same | same |
| `.text` | ~6.1 MB | ~486 KB (~49 KB in scope) | ~557 KB (~55 KB in scope) |
| Image base | `0x00400000` | `0x10000000` | `0x10000000` |
| Build date | 2026-11-10 (legacy: 2014-11-19) | 2014-11-19 (unchanged in 2026) | 2014-11-19 (unchanged in 2026) |
| DRM wrapper | none | not checked | not checked |
| Rich header | absent (so the exact compiler build has to be found from the CRT) | | |

The DLLs match with the exe's compiler flags and LTCG link unchanged.

## Pipeline

```
setup ──► scope ──► queue ──► task next / agent ──► match ──► build ──► status
(paths,   (what's    (leaves-   (bundles for one     (LTCG      (hybrid    (PROGRESS.md)
 exe hash) in scope)  first)     function each)       verify)    exe)
```

| Command | What it does | Output |
|---|---|---|
| `c5d setup` | Finds the game (Steam libraries), checks the build hash of the exe and both DLLs, finds Ghidra, Java and the VC++ 2008 compiler, writes `config.local.json`, builds scope + queue, runs a test match | `config.local.json` |
| `c5d analyze` | Ghidra headless import and analysis (needed for task bundles), plus function export. The shared list is `modules/exe/data/functions.csv`; maintainers refresh it from this export. | `ghidra_proj/`, `build/functions.csv` |
| `c5d scope` | Classifies every function: game code vs import stubs, thunks, CRT (byte signatures from the compiler's static libs), ATL/MFC names, compiler EH funclets (found through their parent's FuncInfo; see "Exception-handling funclets"). Manual ranges go in `scope_overrides.txt`. | `build/scope.csv` |
| `c5d boundaries [--write]` | Finds functions Ghidra split in two (an early `ret`, then a tail reached only by a jump from the first part), and listed entries that sit inside another function's code (Ghidra misread a stretch of code; the real start may be missing, written as `new`), functions whose range took the int3 padding after a final call that never returns, and adds them to `boundary_overrides.txt`. Every tool reads the function list through those fixes. | `boundary_overrides.txt` |
| `tools/sdk_vtables.py` | Names engine functions from the SDK interface headers: finds each interface's `QueryInterface` through its GUID, then its vtable | `modules/exe/names/sdk_vtables.csv` |
| `c5d lib build\|identify <name>` | Statically linked libraries rebuilt from their own source (`tools/libbuild.py`, `modules/<id>/libs/<name>/`). `build` compiles the vendored, unaltered source with the vendor's flags and compiler (OpenSSL: VS2005 SP1, `setup --vc8`). `identify` names the library's functions in the binary from that build and checks every reference between them. See `docs/openssl-rebuild.md`. | `build/<module>/libs/<name>/obj/`, `modules/<id>/symbols/libs/<name>.txt` (committed) |
| `c5d queue` | Call graph, calling-convention guess (stack / thiscall / custom LTCG registers), call depth, LTCG clusters. Leaves first. | `build/exe/queue.csv`, `modules/exe/data/callgraph.csv` (committed) |
| `c5d classes [0x<addr>] [--top N]` | Classes found from vtables (`tools/classes.py`): vtables are the code-pointer tables that constructors/destructors store into objects, and their slots are the virtual members. Lists classes by unmatched members, or one class in full. Names come from a claiming header, the SDK, RTTI, or matched members' symbols. A header claims a class with `// c5d-vtable: 0x...`. Bundles for methods outside any vtable get the class and related methods found through same-object calls (`this` passed along in ecx). | |
| `c5d task next --n N` | Writes a self-contained bundle per ready function: rules, its class (members, status, and the claiming header inlined), disassembly, Ghidra C, references with names/conventions/status | `build/<module>/tasks/<addr>/TASK.md` |
| `c5d task check <addr>` | Verifies one function and logs the attempt | `build/attempts.jsonl` |
| `c5d agent --n N --tries T [--remote]` | Runs `agent_cmd` from `config.local.json` on each bundle (prompt on stdin), checks, retries with the diff. Any CLI agent works, e.g. `["claude", "-p", "--permission-mode", "acceptEdits", "--output-format", "json"]`. With JSON output, the token usage it prints is summed per task (`build/exe/tasks/<addr>/usage.json`) and sent by `remote report`. `--remote` claims from the server and reports each result. Runs one function at a time. | as above |
| `c5d match` | LTCG build of all `modules/exe/src/` + verification; a full run updates `modules/exe/progress/status.csv` | |
| `c5d build` | Hybrid exe: every function in `modules/exe/src/` relocated into a copy of the game exe (see "Hybrid build") | `build/exe/hybrid/` |
| `c5d status` | Progress summary | `PROGRESS.md` |

The SDK headers come from the public Community Patch repo (sparse checkout of
`CvGameCoreDLLUtil/` into the git-ignored `third_party/`):

```bash
git clone --depth 1 --filter=blob:none --sparse https://github.com/LoneGazebo/Community-Patch-DLL.git third_party/Community-Patch-DLL
git -C third_party/Community-Patch-DLL sparse-checkout set CvGameCoreDLLUtil
```

Automated work goes in `modules/exe/src/auto/f_<address>.cpp`. Move it into a proper area
folder once the class it belongs to is known.

## Website and claim service (`server/`)

**Enabling Mac reservations on civ5decomp.com starts with a queue import.**
A Mac contributor generates the function list. The site maintainer imports it into
the running service's database. Contributors then reserve functions through their
own site accounts. [Mac queue handoff and shared reservation commands](modules/mac/README.md#enable-shared-mac-reservations)

A coordination server written with the Python standard library only (`http.server`
+ `sqlite3`). It hosts the progress dashboard, the contribute/terms/account pages,
and the claim API. **The server never stores game bytes**: only addresses, sizes,
names, statuses, claims and activity. Code moves through GitHub pull requests.

```
contributor                      server                         maintainer (has the game)
c5d remote claim  ──────────►  hands out ready functions,      git pull
  (bundles built locally)       4 h lease, max 25 per user      python tools/c5d.py match
c5d remote report ──────────►  marks "reported"                python server/manage.py verify
  (re-checks locally first)                                       -> "matched", leaderboard, trend
open a PR with modules/exe/src/auto + modules/exe/symbols/auto
```

**Try it locally** (dev sign-in, no GitHub needed):

```bash
python server/manage.py import
python server/dev.py
```

Then open `http://127.0.0.1:8765/dev-login?login=you`. Tests: `python -m pytest tests/`.

**Deploying publicly** (a small Linux VPS; ready-made files are in `deploy/`):
1. Clone the repo to `/opt/civ5-decomp`, then install the systemd units and the env file
   as described at the top of `deploy/c5d.service`. Fill in `/etc/c5d.env` (template:
   `deploy/c5d.env.example`): `C5D_PUBLIC_URL`, a long random `C5D_SESSION_SECRET`,
   `C5D_DB=/var/lib/c5d/c5d.sqlite`, and `C5D_ADMINS=<your GitHub login>`. The server binds
   `127.0.0.1` only. Never set `C5D_DEV_AUTH` in production.
2. Install Caddy and use `deploy/Caddyfile` (change the domain). It handles HTTPS
   certificates, HSTS and the body size limit, and passes the client IP for the logs.
3. Create a GitHub OAuth app (GitHub → Settings → Developer settings → OAuth Apps)
   with the callback `https://your-domain/auth/callback`, and set `GITHUB_CLIENT_ID` /
   `GITHUB_CLIENT_SECRET`. No scopes are requested; the server only reads the public login.
4. Seed the DB once: copy `server/data/c5d.sqlite` (after `manage.py import`) to
   `/var/lib/c5d/`, or run the import there with your `build/exe/queue.csv` (it contains
   addresses, sizes and names only). After that, never copy the DB over the live one:
   that would wipe claims and reports made since.
5. Sign in on the site, create a token on `/account`, and `c5d remote login` with it.
   Verification runs on GitHub (see "Verification without the game" below): twice a day
   and on every push to `main`, `.github/workflows/verify.yml` matches everything and pushes
   the results. Add a repository secret `C5D_ADMIN_TOKEN` with an API token of an admin login.
   `push` sends `modules/exe/progress/status.csv`, the boundary fixes and readiness (which functions
   have all callees matched, worked out from the committed call graph `modules/exe/data/callgraph.csv`)
   to `POST /api/admin/verify` (only logins listed in `C5D_ADMINS`, bearer token only). So
   merging a PR is all it takes: functions whose callees just matched start being handed out. Reported matches that
   aren't verified within 14 days (no PR, or the PR wasn't merged) go back to the pool.
6. Automatic deploys: `.github/workflows/tests.yml` runs the server tests on every push.
   On the VPS, `c5d-deploy.timer` runs `deploy/autodeploy.py` every 2 minutes as root: when
   `origin/main` has moved and its `tests` workflow passed, it fast-forwards
   `/opt/civ5-decomp`, restarts `c5d` if anything under `server/` changed, and rolls back if
   `/healthz` doesn't answer. Nothing on GitHub can reach the server. Install once:
   `sudo cp deploy/c5d-deploy.service deploy/c5d-deploy.timer /etc/systemd/system/ &&
   sudo systemctl daemon-reload && sudo systemctl enable --now c5d-deploy.timer`.
   If the repo is private, also create `/etc/c5d-deploy.env` (root, chmod 600) with
   `C5D_GITHUB_TOKEN=` a fine-grained token for this repo with Contents: read and Actions: read.
   Logs: `journalctl -u c5d-deploy`. Changes to the systemd units, the Caddyfile or
   `/etc/c5d.env` still need installing by hand.
7. Backups: `c5d-backup.timer` runs `manage.py backup` nightly (SQLite online backup into
   `/var/backups/c5d`, keeps 14). Copy that folder off the VPS now and then.
8. Monitoring: `GET /healthz` returns `{"ok": true}` when the server and DB respond. Point
   an uptime checker at it. `/api/stats` is computed at most every 30 s (sooner after any
   write), so dashboard traffic doesn't rerun the aggregate queries.
   Sessions: users can "Sign out everywhere" on `/account`. To lock someone out, run
   `python server/manage.py revoke <login>` on the server; it ends their browser sessions and
   deletes their CLI token (`--keep-token` leaves the token working). Changing
   `C5D_SESSION_SECRET` signs everyone out.
9. Before launch: fill in the contact address and get the draft terms in
   `server/static/legal.html` reviewed.

## Verification without the game

Matching needs the original binaries, which can't leave your machine. CI uses fingerprints
instead (`tools/fingerprint.py`):

- `python tools/c5d.py [--module <id>] fingerprint` (maintainers, once per module; needs the
  binary) writes `modules/<id>/data/fingerprints.csv`: per function, a SHA-256 of its original
  bytes and of the bytes up to the next function, plus `modules/<id>/data/fingerprints.json`
  (import and export tables), and `modules/<id>/data/eh.json` (each exception-handling
  parent's FuncInfo shape, and its funclets' addresses, sizes and hashes). No game code:
  hashes can't be turned back into bytes. A module takes part in CI once its fingerprints
  are committed; without an `eh.json` its funclets just aren't checked.
- `python tools/c5d.py match --fingerprints` (automatic when the exe isn't there) links as
  usual, rewrites every reference in our code to the address the original must have there
  (from the symbols files), and compares hashes. Equal hashes mean the same code and the same
  references. A DIFF can't show *where* it differs; run `match` with the exe for that. A
  function with references not in any symbols file is `UNVERIFIED`.
- `.github/workflows/verify.yml` does this on Linux: VC++ 2008 SP1 (`VCForPython27.msi`,
  fetched from Microsoft and checked against its SHA-256 by `.github/ci/vc2008.sh`) runs
  under Wine; paths are passed as `Z:\...` (`tools/config.py`). Pull requests get a check
  that fails if a function in their files doesn't match; `main` also sends the results to
  the site. The per-module loops are `.github/ci/{match,report,push}_modules.sh`, which also
  run locally (`bash .github/ci/match_modules.sh full`).

## Exception-handling funclets

A function with `try`/`catch`, or with local objects that need destroying, compiles to
more than its own body (`tools/eh.py`):

- the function registers a handler stub in its prologue (`push -1`, `push <stub>`,
  `mov eax, fs:[0]`, interleaved with the rest of the prologue);
- the stub is `mov eax, <FuncInfo>` / `jmp __CxxFrameHandler3` (with a `/GS` cookie
  check in front when the function has a cookie);
- funclets: the unwind actions that destroy locals, and the catch blocks.

FuncInfo, in `.rdata`, lists the funclets: one unwind action per state, one handler per
catch clause. None of it can be written as source, because it all comes from the parent's
source. So:

- `c5d scope` files the funclets and stubs as `eh_funclet`, with the parent in the detail
  column, and the queue never hands them out.
- `c5d match` compares them when it compares the parent: FuncInfo's shape (states, what
  each one unwinds to, try blocks, and catch clauses with their adjectives, caught type by
  name, and where the object goes), then each funclet and the stub byte for byte, with
  references checked the way a function's are. Funclets are paired by what they do
  (`unwind 2`, `catch 0.1`), not by address: the linker folds identical stubs and funclets
  across functions (one stub in the exe serves 6 parents). A parent is only `MATCH` when
  all of that matches. The output adds an `EH table`, `EH unwind N`, `EH catch T.C` and
  `EH stub` line for each part (all of them with `-v`), with a side-by-side diff for a
  funclet that differs.
- In fingerprint mode, the original side comes from `data/eh.json`.

The parent's own `push <stub>` resolves to the original's stub through this pairing too,
so it needs no symbol.

## Configuration

- `config.json` (committed): compiler flags, pinned tool versions, and `modules`: each
  binary's file name and build hash, plus any `legacy` builds (the exe's 2014 build).
- `config.local.json` (git-ignored, written by `c5d setup`): this machine's game, Ghidra and
  MSVC paths, plus the server login, `model` and `agent_cmd`. Its keys override `config.json`.

## Two builds of the exe

In November 2026 Steam shipped a recompiled `CivilizationV_DX11.exe` (same compiler, every
address moved; the two DLLs didn't change). The project moved to it, since that's the exe
everyone has. The 2014 build is kept as a **legacy build**: view-only, nobody claims or
writes code for it, but CI keeps checking every match against it and the site can show it.

- `modules/exe/` is the 2026 build: its sources, symbol files and data are at 2026 addresses.
- `modules/exe/legacy/2014/` holds the 2014 build's data, boundary fixes and results, its
  `addrmap.csv` (2026 to 2014, from `tools/buildmap.py`), and the matches that exist only in
  2014 (`src/`, `symbols/`: functions whose code changed or that the 2026 exe doesn't have).
- `python tools/c5d.py --build 2014 match` checks the 2014 build (always fingerprint mode). It
  translates the shared symbol files through the address map, adds the legacy-only ones, and
  reads and links files in their 2014 order so the 2014 results stay exactly as they were.
  Only `match` and `status` accept `--build`.
- On the site the 2014 build is the module `exe-2014`.

Symbol names from before the move still carry their 2014 address (`SetupEventTable_004023c0`);
no tool reads addresses out of names. New names use 2026 addresses.
- `modules/<id>/data/functions.csv` (committed): each module's shared function list
  (addresses, sizes, Ghidra names; no code), so everyone uses the same addresses whatever
  Ghidra version they have.
- The module a command works on: `--module <id>`, else the module of a qualified address
  (`db:0x...`) or source path (`modules/db/...`) on the command line, else `$C5D_MODULE`,
  else `exe`.

Every toolchain command refuses to run until setup is done, and refuses a binary whose hash
doesn't match (the hash is cached by size + mtime, so this costs nothing).

## Hybrid build: testing as we go

We don't wait for 100% to rebuild and check the exe. `c5d build` takes our `/LTCG`-linked
code for every function in `modules/exe/src/` and writes it into a copy of your own exe at the original
addresses, re-pointing every call, jump, global and switch table:

- **Matched functions** are written in place, and the result must be **byte-identical** to the
  original (SHA-256 of the whole file). This proves, at every stage, that the rebuilt
  functions and the relocation from our link back to the game's addresses are right.
- **`--diff`** also patches in non-matching functions whose calls and globals all check out:
  our version goes in a new `.c5d` section and the original entry jumps to it. Functions with a
  custom LTCG register convention are skipped unless you pass `--force`. The exe then runs our C++
  for those functions (ASLR is turned off and the signature is dropped), so you can play-test
  decompiled logic before it matches byte for byte.
- **`--run`** copies the hybrid into the game folder as `CivilizationV_DX11_c5d.exe` (with a
  `steam_appid.txt` if there isn't one) and starts it. **`--clean`** removes both.

First run (2026-11-15): all 32 matched functions rebuilt into a byte-identical exe; with
`--diff`, `KindQueryObject::GetKindFlags` (equivalent, but `lea` operands in a different order)
runs from `.c5d`. The other 7 DIFFs stay original: 6 have references that don't check out yet,
and 1 is custom-convention.

The hybrid exe is built from each player's own copy and is never shared.

## Parallel workers

Each worker passes `--worker <id>`, which gives it its own build folder
(`build/work/<id>/`). `c5d task next --worker-prefix w` claims each task for its
own worker (`build/exe/claims/`). A worker writes only `modules/exe/src/auto/f_<addr>.cpp` and
`modules/exe/symbols/auto/f_<addr>.txt`. `modules/exe/symbols.txt` plus every `symbols/**/*.txt` file are
merged, so workers never edit the same file. LTCG links leave out files claimed
by *other* workers, so a half-written file can't break anyone else's build.
`c5d task release <addr>` drops a claim. Twenty workers ran at once in the trial without
interfering.

`task next` and `agent` also claim on the server (`c5d remote login` first), so nobody else is
handed the same function; ones someone else holds are skipped. They never fall back to local-only
claims on their own: everyone's local queue has the same order, so a claim the server doesn't
know about almost always collides with what it hands out next. Not being logged in, or the
server failing, stops the run. `--local` claims only on this machine on purpose (offline work,
or functions agreed with the others) and says so. `task release` never stops: a claim it can't
drop on the server just expires.

### Per-file compiler flags

Firaxis's build used **different settings per source file**. Most code is
`/arch:SSE2 /fp:fast` (the default in `config.json`), but some files (for example some Lua
bindings) use x87 floating point, and the NVAPI library is unoptimised. Add a line in
the first 40 lines of a source file to change its flags:

```cpp
// c5d-cflags: -/arch:SSE2 -/fp:fast      (remove flags)
// c5d-cflags: +/Od                       (add flags)
// c5d-cflags: -/GL                       (no link-time code generation for this file)
```

**`-/GL`: files the original compiled without `/GL`.** The match build compiles every file
with `/GL` and links with `/LTCG`, but much of the original wasn't built that way. The
binaries' Rich headers count the objects by compiler: the exe has 324 LTCG C++ objects
against 444 plain ones (plus 349 built with VS2005), and the db DLL has no LTCG objects
at all. In a plain object the code is final at compile time, so LTCG can't realign its
stack, give its callees register conventions, or inline across files. With `-/GL`, the
file goes into the same `/LTCG` link without `/GL` and keeps its compile-time code.

Reach for it when a function matches in `--obj` mode but not in the default mode, and the
LTCG diff shows one of those effects: an extra `and esp, -8`, a callee's argument moved
into a register, or a call into another file inlined. In the db module, try it first.
Checked on `db:0x10004510` (`SetSavePoint`) and exe `0x007680b0`: both match with it and
didn't without it, and the full builds lose no other match.

**`// c5d-pch:`: files compiled through a precompiled header.** In the original, most calls
to the C++ library's small members (`std::string::c_str` and `size`, the streams' `rdbuf`
and `fail`, ...) go to msvcp90's exported copies instead of being inlined: the exe calls
`c_str` through its import at 264 sites. Our compiler inlines them under every `/O` and
`/Ob` setting. VC++ 2008 calls them instead when their headers come from a precompiled
header, while it still inlines everything else and optimizes as usual. Firaxis built
through PCHs, so name the library headers the file's PCH should hold:

```cpp
// c5d-cflags: -/GL
// c5d-pch: stdio.h string
```

The matcher builds the PCH once per header list and flag set (`build/pch/`), then compiles
the file with `/FI` + `/Yu`. Combine it with `-/GL`: under `/GL`, link-time code generation
sees the bodies and inlines them anyway. Reach for it when the original calls
`msvcp90.dll!?c_str@...` (or `size`, `rdbuf`, `fail`, ...) through its import and our build
inlines it. Checked on `db:0x10002420` (a string hash that calls `size` and `operator[]`
through the imports): it matches only this way.

### Fake matches (`c5d-review`)

A **fake match** has identical bytes, but its source uses a trick the original surely
didn't: `volatile` to pin instruction order, an array standing in for a vtable, a
`#pragma`. They're normal early on and don't block progress. Mark them in the first 40
lines of the file so they can be found and fixed once more of the class or file is known:

```cpp
// c5d-review: fields are volatile only to keep the stores in order
```

`c5d status` counts them in PROGRESS.md; `git grep c5d-review` lists them.

Inline asm (`__asm`, `__declspec(naked)`, `_emit`) isn't a fake match. It isn't a match at all,
because it reproduces the bytes by construction. If C++ won't match, release the task. The
only exception is code that was genuinely asm in the original; see CONTRIBUTING.md.

## Trial: 20 functions, 20 parallel agents (2026-11-15)

Each fresh agent saw only its `TASK.md` bundle. Functions were taken from the queue at
20, 61 and about 202 bytes.

| | Result |
|---|---|
| Tasks | 20 (6 small, 8 medium, 6 large) |
| Matched | **18 of 20**. Of the 17 that turned out to be in scope, **16 MATCH and 1 DIFF (94%)**. The other 3 were NVAPI library code (2 matched); NVAPI is now out of scope and those files are dropped. |
| Open DIFFs | `0x46b110`: the original has `add [mem],1` where we get `inc [mem]`; cause unknown. NVAPI `0x8ae260`: unoptimised stack-slot order. |
| Time per task | 29 s to 285 s, median about 90 s |
| Tokens per task | 55k to 87k, about 63k on average (about 1.3M for the trial) |
| Iterations | 1 to 12 matcher runs; most matched in 1 or 2 |

Before the fixes below, 5 of those matches were DIFFs caused by the harness, not
by the agents' C++.

What the trial found and fixed:
- **`/arch:SSE2 /fp:fast`** is the project default (found independently by two agents).
- **Mixed per-file flags** (an x87 Lua binding), now supported with `c5d-cflags`.
- **Switch jump tables:** the compiler appends them after the code. The matcher now
  checks them separately, as offsets from the function start, and resolves
  references inside a function relative to that function.
- **NVIDIA NVAPI** is statically linked: 387 wrappers at `0x8a88c0–0x8bb02a`, now
  out of scope.
- **Review flag:** one constructor (`0x6aab90`) was matched by writing the vtable
  pointer through a declared array instead of a real virtual class. The bytes match, but
  the source should be made idiomatic once its class is known.

## Findings so far

- **Scope:** Ghidra finds 20,152 functions. **19,175 (4.53 MB) are game code
  and in scope.** Out of scope: 387 NVAPI wrappers, 231 compiler EH funclets, 211
  import stubs, 84 thunks, 43 CRT objects and 21 other library functions. The CRT (`msvcr90`), C++
  library (`msvcp90`), Lua, Miles, zlib, Steam and the game database and
  localisation code are all separate DLLs. ATL string templates are header code,
  so they stay in scope.
- **Exception handling (2026 build):** only 40 functions register a C++ EH handler
  (25 stubs after folding, plus 2 `/GS` ones in the CRT), with 36 funclets between them.
  Nearly all are TBB and C++ library code around `0x401000–0x408000`, plus a few at
  `0x489ad0`, `0x799e60` and `0x7de310–0x7df7f0`. The stubs and most funclets sit at
  `0x927700–0x9279c9`; the other 15 funclets are next to their parents' code. All of it
  comes before the last import stub, so in this build the `eh_tail` rule (everything after
  that stub) doesn't catch funclets. It catches what look like compiler-generated atexit
  destructors.
- **SDK names:** the GUID → `QueryInterface` → vtable method gives 390 functions
  their real interface names (`CvEngineUtilityImpl::*` via `ICvEngineUtility4` at
  `0x9ea718`, and `CvUserInterfaceImpl::*` via `ICvUserInterface2` at `0xa04240`).
- **Conventions:** 9,438 thiscall, 8,487 stack and 1,637 custom LTCG register
  conventions. About 4,980 functions are "ready" (no undecompiled callees).
- **Function sizes:** Ghidra's size counts addresses across disjoint ranges
  (switch tables). The scope step uses the real extent instead.
- **Exports give us free names:** the exe exports Firaxis engine functions
  (`FSBA*`, `FJobSet*`, `GetLogFileMgr`, ...) for the gameplay DLL to call.
- **Confirmed LTCG + `/Ob1`:** the exe was built with `/GL` + `/LTCG`, and inlining
  limited to functions marked `inline` (`/Ob1`). Evidence: `FSmallObjectAllocator::IsSmallBlock`
  (`this` in EDI, `p` in EAX, `ret 4`) matches only when linked with `/LTCG`,
  and only with `/Ob1`. With `/Ob2` the linker inlines it into its single caller.
- **Compiler/flags:** `cl 15.00.30729.01 /O2 /Ob1 /Gy /MD /EHsc /GR /arch:SSE2 /fp:fast`
  (see `config.json`), with per-file exceptions (see "Per-file compiler flags").
- **Inline helpers live in headers:** `FSBAHasAllocatorForSize` contains an
  inlined copy of the lookup that `0x81c360` performs out of line. Under `/Ob1`, that
  means an `inline` header helper (`FindAllocatorForSize`) used by both.
- **`FMalloc` is inlined everywhere:** the engine's allocation path
  (`GetSmallObjectAllocator`, then `GetAllocatorForSize`, then `Allocate`, falling back to `malloc`) is an
  inline helper. `GetSmallObjectAllocator` has 329 call sites, `GetAllocatorForSize` 187
  and `Allocate` 200. Reconstructed in `include/FMemory.h`.
- **STL built with `_SECURE_SCL=0` and `_HAS_EXCEPTIONS=0`** (2026-11-15), now in
  `config.json`. Found on `vector::_Umove` (`0x626aa0`), which only matches without the
  checked-iterator code and the try/catch in `_Uninit_copy`. Adding both project-wide
  changed no other match.
- **`new` has no EH cleanup:** the exe's `new T` sites have no unwind frame. A class
  `operator new` or std placement new adds one under `/EHsc`; a tagged placement
  new with no matching delete (`FNEW(T)` in `FMemory.h`) reproduces the original shape.
- **No PGO:** no hot/cold function splitting found (0 functions with ranges more than 64 KB apart).
- **Open problem: LTCG register choice in the allocator cluster.** Our link passes
  `this` to `GetAllocatorForSize`/`Allocate` in ECX/ESI, where the original uses EDI
  at every one of its ~190 call sites. This is the only remaining difference in 6 functions
  (`FSBAAllocate`, `FSBAHasAllocatorForSize`, the two helpers, and two `FMalloc`
  callers). What we tried:
  - adding real callers: no change
  - giving the pool callee (`0x81be80`) a real body: no change
  - other `/O` flags: no change

  The leading theory is that the choice depends on the whole set of call sites
  (hundreds of inlined `FMalloc` expansions), so it should resolve as more callers
  are decompiled. Next experiments: decompile `GetSmallObjectAllocator` (the first
  caller in the same file), and try reordering functions or files within the link.
- **Open problem: LTCG stack alignment.** Some original functions start with
  `push ebp / mov ebp, esp / and esp, -8`, which realigns the stack to 8 bytes so the
  function and its callees get aligned `double`/SSE slots. LTCG decides this at link
  time from the whole call graph, not from the function's own source. Our partial build
  sees a different graph, so it emits the same body without the realignment. No source
  change inside the function fixes this. Release such tasks rather than forcing them.
  Seen on `0x0074b3b0` (removed) and the `atexit` initializer `0x009c4640` (released).
  Like the register-choice problem, it may resolve as more of the surrounding code is
  decompiled. Microsoft doesn't document the exact rule. When the original has *no*
  realignment and ours does, the function probably came from a plain (non-`/GL`) object:
  try `// c5d-cflags: -/GL` (see Per-file compiler flags). It also goes the other way: the
  db's `stringstream` parse helpers (`db:0x100086e0`, `0x10008760`, `0x100087e0`) match
  in `--obj` mode, but our LTCG link adds a realignment that the original lacks.
- **Solved: LTCG and `_Raise_handler`.** With exceptions off (`-/EHsc`), a library throw
  expands to the inline `stdext::exception::_Raise()`, which checks `std::_Raise_handler`
  and then calls it. The original compares the handler in memory and then loads it again
  (`cmp dword ptr [eax], 0` / `je` / `mov eax, [eax]`), while an LTCG link loads it once
  into a register. The original's code here wasn't built with `/GL`: add `-/GL` to the
  file's `c5d-cflags` (see Per-file compiler flags). `std::_Allocate` at `db:0x10001c60`
  matches that way. The same applies to `db:0x10001da0` and the `std::list<T>::_Incsize`
  copies (`db:0x10002f50`, `0x10003020`, `0x1000cac0`, `0x100726a0`).

## Phases

1. **Slice:** match one small function by hand, end to end. This proves the
   compiler and flags, and tells us whether `/LTCG` was used.
2. **Harden:** build a `match` command that ignores relocations, set up the
   class-definition library, and match 20 to 50 functions to measure the hit rate.
3. **Scale:** add the function queue, the AI agent loop and progress tracking (plus the site).
4. **More binaries:** the database and localization DLLs as modules beside the exe, with their
   bundled SQLite and ICU out of scope (2026-11-17).
5. **The Mac build:** the macOS binary as a module, `modules/mac/`
   (see its [README](modules/mac/README.md)).

## Layout

```
config.json        shared settings: compiler flags, tool versions, and "modules" (each
                   binary's file name and build hash: exe, db, loc; legacy builds)
config.local.json  this machine's paths, server login, agent_cmd (git-ignored; `c5d setup`)
CONTRIBUTING.md    contributor setup guide
PROGRESS.md        generated summary
modules/exe/       CivilizationV_DX11.exe (the DLLs get modules/db/ and modules/loc/)
  src/             matched function source; src/auto/ is agent-written (f_<address>.cpp)
  symbols.txt      address <-> symbol map (drives `match`), plus symbols/**/*.txt
  data/            functions.csv (the shared function list), callgraph.csv, fingerprints
  names/           readable names from other sources (SDK vtables)
  progress/        status.csv: per-function match status (committed)
  boundary_overrides.txt, scope_overrides.txt   manual boundary and scope fixes
modules/mac/       the macOS build (see its README.md)
include/           reconstructed class declarations ("blueprints"), shared by all modules
tools/c5d.py       CLI: `setup`, `analyze`, `dump`, `match`, `build`, ... (`--help`)
tools/config.py    config.json + config.local.json loading, module paths
tools/scope.py     scope classification
tools/workqueue.py call graph, conventions, leaves-first queue
tools/tasks.py     task bundles + agent loop
tools/sdk_vtables.py SDK interface names
tools/setup_env.py `c5d setup`: discovery, exe hash, toolchain checks
tools/buildmap.py  address map between two builds of a binary (maintainers)
tools/port_build.py one-off: move a module onto a new build, old one to legacy/
tools/addrmap.py   reads legacy/<build>/addrmap.csv for `--build` runs
tools/hybrid.py    `c5d build`: relocate our code into a copy of the exe
tools/binfmt.py    PE / COFF readers (exports, imports, base relocations)
tools/ltcg.py      /GL + /LTCG build, placeholders, linked comparison
tools/xrefs.py     find callers of an address in the exe
tools/ghidra/      Ghidra headless scripts
build/<module>/    generated output per module; build/objcache/ is shared (git-ignored)
```

## Quick start

### macOS

From the checkout, run `python3 tools/c5d.py setup` with Python 3.10+ and your Steam
copy of Civilization V installed. Setup finds the Mac app and checks its executable's
SHA-256 against the recorded build. [Mac tools and setup instructions](modules/mac/README.md#verify-your-steam-install)

### Windows

```bash
python tools/c5d.py setup     # find + check everything, write config.local.json
python tools/c5d.py analyze   # one-time Ghidra database (for task bundles)
python tools/c5d.py dump 0x00813940   # disasm + decompile to build/exe/dump (local only)
python tools/c5d.py match             # compile modules/exe/src/ and compare against the exe
python tools/c5d.py build             # hybrid exe, verified byte-identical
```

## Matching a function

1. Add `<address> <decorated name>` to `modules/exe/symbols.txt` for the function, plus
   any functions or globals it references.
2. Write it in a `.cpp` under `modules/exe/src/` (one area per folder), and put class
   layouts in `include/`.
3. Run `python tools/c5d.py match` (add `-v` for detail). By default this is
   **LTCG mode**: every file in `modules/exe/src/` is compiled with `/GL` and linked together with
   `/LTCG` into a throwaway DLL, so the linker makes the same whole-program
   decisions as Firaxis's build. Anything not decompiled yet becomes a generated
   placeholder. Each function is then compared with the exe. Every call, jump
   and global address must point where the original does (resolved via
   `modules/exe/symbols.txt`, the linker map and the import tables). `--obj` is a faster
   per-file mode that is only reliable for simple leaf functions.
   `python tools/xrefs.py <addr>` lists the exe's callers of a function.
   - `MATCH`: identical, and every relocation target is verified.
   - `MATCH?`: identical bytes, but some relocation targets are unknown (add them to `modules/exe/symbols.txt`).
   - `DIFF`: a side-by-side disassembly with `!!` on differing lines
     (`r` = differs only in a relocation that checked out).

## License

The tooling, website and contributor-written source are under the [MIT License](LICENSE). It grants no rights to Civilization V itself: no game files are in this repository, and you need your own copy of the game to build anything.

