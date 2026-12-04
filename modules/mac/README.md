# modules/mac: the macOS build

The decompilation of the Mac version of Civilization V: the main Mach-O binary inside
the app bundle (`Civilization V.app/Contents/MacOS/`). It is a module like `exe`, `db`
and `loc`, with the same layout. Tools see a module only once `config.json` lists it.

## Layout

Same as the other modules (see the README's Layout section):

| Path | What goes there |
|---|---|
| `src/auto/` | matched functions, `f_<addr>.cpp` |
| `symbols/auto/` | their symbol files, `f_<addr>.txt` (Itanium-mangled names) |
| `symbols.txt` | hand-kept address/symbol map |
| `include/` | headers only the Mac build needs (see Headers below) |
| `data/` | `functions.csv`, `callgraph.csv`, fingerprints, from the Ghidra export |
| `progress/` | `status.csv` |
| `names/` | readable names from other sources |
| `boundary_overrides.txt`, `scope_overrides.txt` | manual fixes, same format as the exe's |

Module ids must be letters only: `config.module_from_argv` reads a `mac:0x...` address
prefix only when the part before the colon is alphabetic. If the app ships the database
or localization code as separate dylibs, they become their own modules (`macdb`,
`macloc`), not subfolders of this one.

## Getting the binary without a Mac

SteamCMD can download another platform's files for a game you own:

```
steamcmd +@sSteamCmdForcePlatformType macos +login <user> +app_update 8930 validate +quit
```

Keep the app outside the repo (`game/` is git-ignored). Like every game file, the
binary, its dylibs and anything derived from them never get committed.

## Plan

Each step names whether it needs a Mac (or the original Apple toolchain).

1. **Skeleton** (no Mac): this folder and the docs.
2. **Config entry** (binary needed, no Mac): add `"mac"` to `config.json` `modules` with
   `file`, `build_hash` and `build`, plus new keys the Windows modules don't have:
   `format` (`"macho"`), `arch`, and a per-module `compiler`/`cflags` that fall back to
   the global ones. The tools must still run with a module that has no data yet.
3. **Mach-O reader** (binary needed, no Mac): `tools/binfmt.py` only reads PE. Add a
   `MachOImage` with the same interface as `PEImage` and an `open_image()` that picks
   the right one, then use it at every `PEImage(` call site.
4. **Ghidra export** (binary needed, no Mac): `c5d --module mac analyze`, then
   `data/functions.csv`. Check early whether the binary keeps its symbol table: real
   names would help name functions in the Windows exe too.
5. **Find the compiler** (needs the Apple toolchain): which GCC / llvm-gcc / clang and
   Xcode version built it, and with which flags. Then match one small function by hand,
   end to end, the same "Slice" step the exe started with.
6. **Matching support** (needs the Apple toolchain): read Mach-O `.o` files and their
   relocations, and compile through the module's own compiler. `c5d build` (the hybrid
   exe), LTCG and the exception-handling tooling are MSVC-only: leave them out at first.

## Headers

`include/` is written against the MSVC ABI. The Mac build differs in ways that change
layouts: `wchar_t` is 4 bytes, names use Itanium mangling, and vtables are laid out
differently (two destructor entries, for example). Keep shared declarations in
`include/`; put what differs in `modules/mac/include/`, and use `#ifdef __APPLE__` only
where a split file would be worse.
