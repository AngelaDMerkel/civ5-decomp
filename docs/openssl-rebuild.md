# Rebuilding the exe's OpenSSL from source: design

Draft, 2026-11-29. Step 0 (feasibility) is done; the rest is planned. The name map lives in `build/exe/openssl/namemap.csv` (generated, not committed).

## What we know

- Exe `0x88b000–0x8e6c20` is statically linked **OpenSSL 0.9.8l** (the version string is in the exe, and so are
  `.\ssl\*.c` / `.\crypto\*.c` paths from 166 source files). Only the client side of SSL is linked.
  `0x8e6c20` itself is game code: it calls `0x82f580`.
- The Rich header lists **349 objects from the VS2005 C compiler** (prodid 109, Utc1400_C, build 50727). VS2005
  uses `add reg, 1` where VC2008 uses `inc`. That's the README's "cause unknown" DIFF. No VC2008 flag reproduces it.
- **Firaxis's recipe, found:** OpenSSL's documented no-assembler Windows build (`INSTALL.W32`):
  `perl Configure VC-WIN32` (without `no-asm`, so `opensslconf.h` lacks `OPENSSL_NO_ASM`, and sha512.c keeps its
  inline-asm `__pull64be`), then `ms\do_ms` (`mkfiles.pl` > MINFO, `mk1mf.pl no-asm VC-WIN32` > `ms\nt.mak`).
  Each file is compiled from the root as `.\crypto\...\x.c` with nt.mak's `CFLAG` (`/MT /Ox /O2 /Ob2 /W3 /WX
  /Gs0 /GF /Gy` + defines) and `/Zl`, using **VS2005 SP1, cl 14.00.50727.762**.
- **Result: all 1,246 functions in the range (320,529 bytes) match byte for byte** (relocated bytes masked; jump
  tables after a function included). The first scans counted 1,160 because they skipped the 86 functions Ghidra
  lists with more than one address range; those match too. 196 of them are small functions with several possible names,
  which their references will settle. Compiler comparison:

  | compiler | functions matched |
  |---|---|
  | VC9 (the project's) | 647 |
  | VS2005 RTM 14.00.50727.42 (Express `VC.iso`) | 1,088, a strict subset of SP1's |
  | VS2005 SP1 14.00.50727.762 (Vista SDK ISO), `no-asm` Configure | 1,128 (+30 once jump tables are counted) |
  | VS2005 SP1, `do_ms` recipe above | **1,160 of 1,160** |

- 130 of these were already hand-matched in `src/auto/` under GUESS names (e.g. `Forward_00927cb0` is
  `SSL_pending`).
- Relocation targets aren't checked yet (step 2 does that through the symbol file).
- Name map: `build/exe/openssl/namemap.csv`.

## Goal

Every OpenSSL function in the exe comes from the **unmodified OpenSSL 0.9.8l source, built with the compiler and
flags Firaxis used**. It's checked byte for byte with references, like any MATCH, and included in the hybrid
build. Nobody hand-writes OpenSSL.

## Design

### 1. The library spec and its source (built)

`modules/exe/libs/openssl/` holds everything about the library:

- **`lib.json`:** `name`, `version`, `upstream` (archive URL + SHA-256), `source`, `compiler` (`vc8`), `cflags`
  (nt.mak's `CFLAG` + `LIB_CFLAG` with its `-Iinc32 -Itmp32`, verbatim, `/WX` included), `copy` (the 85 header
  copies nt.mak makes into `inc32/openssl/` and `tmp32/`), `files` (the 288 `.c` files whose objects the exe
  links), and `range`. Generated once from the configured `ms\nt.mak`, so nothing about OpenSSL's build was
  retyped by hand.
- **`source/`:** the 288 `.c` files, the 92 headers they include, `LICENSE` and `README`, all unaltered from the
  tarball, except `crypto/opensslconf.h`, which is `perl Configure VC-WIN32`'s output. `source/UPSTREAM.json`
  records the archive's hashes, every kept file's SHA-256, and for the generated file the command, its own hash
  and the official one. 382 files, 4.7 MB.
  - It isn't in `third_party/` as first planned, because that folder is git-ignored here (it holds fetched SDK
    headers). Kept next to its spec, it's tracked without a `.gitignore` exception.
  - `.gitattributes` marks it `-text`, so git never changes its line endings, and `tests/test_libs.py` fails
    if any file differs from its recorded hash or isn't listed.
- **Patches:** none needed. Firaxis didn't change OpenSSL's source.

### 2. A second compiler: `vc8` (built)

- `config.json` `compilers.vc8`: version 14.00.50727.762, local key `msvc8_bin`, its CRT headers in `INCLUDE`
  next to `Bin`. `python tools/c5d.py setup --vc8 "<VC\Bin folder>"` checks the banner and headers and saves
  `msvc8_bin` in `config.local.json`. It's optional: only `c5d lib` needs it.
- **Where it comes from, as in fnv_decomp:** Microsoft's own *Windows SDK for Vista, Feb 2007 Update* DVD ISO
  (download.microsoft.com, 1.24 GB, SHA-256 `f544c8ec782921a64ffed4b41206aa3d6e16d0cf47c78a5bc26308ae0c2251ea`).
  `Setup\WinSDKCompiler-x86.msi` (Microsoft-signed) holds the compiler. On Windows, mount the ISO and run
  `msiexec /a "<drive>:\Setup\WinSDKCompiler-x86.msi" /qn TARGETDIR=<dir>`; that unpacks files only, and
  `<dir>\VC\Bin` is the folder to pass. On Linux CI: 7-Zip + msiextract, as fnv_decomp's `compilers.sh vc8` does.
- **Headers:** the compiler's own CRT headers, then the Windows SDK headers the VC9 setup already has (they only
  declare; OpenSSL needs `windows.h`/`winsock`).

### 3. `c5d lib` (built, `tools/libbuild.py`)

- `c5d lib build openssl`: copies `source/` into `build/exe/libs/openssl/tree/`, makes nt.mak's header copies,
  and compiles every file with the tree as working directory and a `.\crypto\...\x.c` path, as nt.mak does
  (the paths end up in `__FILE__` strings in the exe). Objects go to `build/exe/libs/openssl/obj/`. It rebuilds
  only when the compiler banner, `lib.json` or a source file changes.
- `c5d lib identify openssl`: names every function of the library in the exe and writes
  **`modules/exe/symbols/libs/openssl.txt`** (generated, committed; loaded like any symbol file). The functions
  are the ones `scope.csv` puts in the `openssl` category. Names come, in order of strength, from:
  1. bytes (relocated bytes masked, switch tables included); where byte-identical candidates remain, the data
     each one points at (its tables and strings) compared with the exe's
  2. references: an identified function's calls say which address their callee has; and a candidate is dropped
     when one of its own calls lands on a function known under another name
  3. link order: the linker keeps each object's functions together and in order

  Then it checks every reference between library functions against the exe.
- **Result: 1,246 of 1,246 named; 6,460 references agree, 0 don't.** One pair, `ec_GFp_mont_group_finish`
  and `_clear_finish`, has identical bodies in one object, so only link order tells them apart.

### 4. Matching, status and scope

- **Link:** `ltcg.build` gains `extra_objs`, and the library's objects are passed in as they are (not /GL, like
  the `-/GL` files today). The VC9 linker accepts VC8 objects. `compare_function` then treats a library function
  like any other symbol. Library objects only join the link for the module they belong to.
- **Status:** these functions get `MATCH` with `source = lib:openssl/ssl/s3_clnt.c` and
  `symbol = _SSL_read`. `PROGRESS.md` gets a "libraries" line (OpenSSL: N of M verified) next to game code.
- **Scope:** add `0x0088b000 0x008e6c20 openssl` to `scope_overrides.txt`, so the task queue never hands
  OpenSSL out again. It still counts toward the 1:1 total through the library line. This can land on its own
  first; it stops the waste right away.
  - fnv_decomp instead keeps linked libraries *in scope* and counts them in its 100%. Open-source zlib is built
    from source; closed SDKs (Havok, Gamebryo) are reconstructed and tagged `HAVOK_LIB`/`GAMEBRYO_LIB`. To match
    that, use a category like `vendored` that is skipped by the task queue but still counted in the main totals,
    instead of an out-of-scope one. Either works with the rest of this design.
- **Leftovers:** functions in the range the library build can't produce get listed in the library's report.
  They're a config or patch problem to solve in the library, not tasks.

### 5. Hand-matched duplicates

- The 130 `src/auto/` files that are really OpenSSL get removed in the same change that makes the library match
  them. Otherwise two definitions claim one address. Their symbols in `symbols/auto/` go too, replaced by
  `symbols/libs/openssl.txt`.
- That deletes other people's matches, so it's a maintainer decision. The credit stays in git history and on the
  server.

### 6. CI and the hybrid build

- `verify.yml`: cache + fetch the vc8 compiler and the OpenSSL tarball (pinned hashes, Wayback fallback like
  vc2008.sh), run `c5d lib build`, and match in fingerprint mode as now. Fingerprints already cover these
  addresses.
- `c5d build` (hybrid): library functions are written in place like matched game functions, so the
  byte-identical rebuild includes OpenSSL compiled from its own source.

## Order of work

0. **Feasibility: done.** VS2005 SP1 + the `do_ms` recipe matches all 1,246 functions; the RTM-only `VC.iso` isn't
   needed for CI.
1. **Done:** scope override for the range, plus the server's `lib` column, set on import (`manage.py import
   [--dry-run]` reads `scope.csv` next to the queue).
2. **Done:** compiler table + `setup --vc8`, the vendored source, `c5d lib build/identify`,
   `symbols/libs/openssl.txt`, `tests/test_libs.py`.
3. Link/compare support for library objects, status and PROGRESS line.
4. Retire the 130 hand-matched duplicates.
5. CI (`vc2005.sh`, tarball cache) and the hybrid build.

### 7. Claim server (`server/`)

The server learns functions only from `manage.py import`, which upserts `queue.csv` rows
(`db.import_functions`) and never removes any. Its own picker (`db.claim(n=...)`) and its in-scope byte totals
therefore keep all ~1,150 OpenSSL functions after the scope override. Changes:

- **Retire on import:** after the upsert, functions of that module missing from the queue (out of scope now) and
  not `matched` get a new status `library` (or `out_of_scope`), and their open claims are dropped. That's the same
  pattern `apply_merges` uses for absorbed pieces, but kept instead of deleted, so history and credit survive.
  `claim` skips them, and stats leave them out of game totals.
- **Library progress:** `apply_verified` already takes per-address statuses from CI. Library functions that
  verify become `matched` with `by_user` NULL and model `lib:openssl`. The dashboard shows them as their own
  line, not as anyone's credit.
- **Already-matched OpenSSL functions** (the 130): they stay `matched` with their original credit. Only the
  source behind them changes.
- Tests in `tests/test_server.py` for the retire step, plus a `manage.py import --dry-run` that prints what it
  would retire before the live import.

## Open questions

- **Licensing:** OpenSSL's license allows redistribution with its notice, but we only download the source, so
  there's nothing to redistribute. CI fetching the VS2005 Express image matches how VC2008 is fetched today. Is
  the maintainer comfortable with that?
- **RTM vs SP1** and **Firaxis config changes:** answered. It's SP1, with no source changes; only the `do_ms` recipe.
