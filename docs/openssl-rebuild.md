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

### 1. A "vendored library" spec per module

`modules/exe/libs/openssl/lib.json` (new; one per library, so it can be reused later, e.g. for zlib):

```json
{
  "name": "openssl",
  "version": "0.9.8l",
  "source": {"url": "https://www.openssl.org/source/old/0.9.x/openssl-0.9.8l.tar.gz",
             "sha256": "ecd054e9eed2e9c1620ba15257e6fc4d882c9a4aea663d23b769e2138de8c91a"},
  "compiler": "vc8",
  "configure": [["perl", "Configure", "VC-WIN32"], ["perl", "util/mkfiles.pl", ">", "MINFO"],
                ["perl", "util/mk1mf.pl", "no-asm", "VC-WIN32", ">", "ms/nt.mak"]],
  "makefile": "ms/nt.mak",
  "range": ["0x0088b000", "0x008e6c20"]
}
```

- **Source, two options:**
  - (a) *Vendor it like fnv_decomp's zlib:* `third_party/openssl-0.9.8l/` keeps only the files the exe uses,
    unaltered, plus an `UPSTREAM.json` with the tarball's SHA-256 and every kept file's SHA-256. Any Firaxis
    change goes in `patches/`. That's simpler for CI and reviewable in the repo. It's a few MB; the full tree is 20 MB.
  - (b) *Fetch it:* check it against the pinned SHA-256 at build time, like `.github/ci/vc2008.sh`. Less in the
    repo, but one more download in CI.
  - Recommendation: (a). It's the proven pattern, and `third_party/` already exists here. The official SHA-1/MD5
    match; the SHA-256 is our own, computed from the verified file.
- **Flags and files:** read from the generated `nt.mak`, so nothing about OpenSSL's build is duplicated by hand.
  Each library file gets compiled; the linker keeps only what the exe uses.
- **Patches:** if Firaxis changed OpenSSL's config (some of the unpaired functions may show that), the difference
  goes in `modules/exe/libs/openssl/patches/*.diff`, reviewed like source.

### 2. A second compiler: `vc8`

- `config.json` gains a `compilers` table: `vc9` (today's, the default) and `vc8`. `config.local.json` gains
  `msvc8_bin`, which `c5d setup` finds or fetches.
- **Fetch, as fnv_decomp does:** Microsoft's own *Windows SDK for Vista, Feb 2007 Update* DVD ISO
  (download.microsoft.com, 1.24 GB, SHA-256 `f544c8ec782921a64ffed4b41206aa3d6e16d0cf47c78a5bc26308ae0c2251ea`).
  Its `WinSDKCompiler-x86.msi` holds cl 14.00.50727.762 (VS2005 SP1). fnv_decomp's `.github/ci/compilers.sh vc8`
  extracts it with 7-Zip + msiextract, then pins a digest of the unpacked tree. That's an official source, and
  better than an archive.org copy. The archive.org Express `VC.iso` (RTM, cl .42) stays useful locally for
  checking RTM against SP1.
- **RTM or SP1: settled, SP1.** RTM matches a strict subset of what SP1 matches.
- **Headers:** VS2005 Express ships no Windows SDK. Use the WinSDK headers we already have; OpenSSL only needs
  `windows.h`/`winsock`, which affect declarations, not codegen. Record it if that turns out wrong.
- `objcache` already keys entries on the compiler, so vc8 objects cache separately.

### 3. `c5d lib` (new `tools/libbuild.py`)

- `c5d lib build openssl`: fetch, verify, extract (safe: no absolute or `..` paths; symlinks become copies),
  configure, compile with `vc8` into `build/exe/libs/openssl/obj/`. Cached by source hash + compiler + flags.
- `c5d lib identify openssl`: the relocation-masked comparison against the exe range (the script that produced the
  numbers above), plus fuzzy pairing for the rest. It writes **`modules/exe/symbols/libs/openssl.txt`**
  (`0x<addr> _SSL_read`, one line per exact unambiguous match), and the ambiguous ones are resolved by their
  references. This file is committed; it's ordinary symbol data.
- After that, matching uses the normal machinery, so references are checked too, not just bytes.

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
2. Compiler table + `vc8` setup + `c5d lib build/identify` + `symbols/libs/openssl.txt`.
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
