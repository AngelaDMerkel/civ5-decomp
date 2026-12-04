# modules/mac: the macOS build

The decompilation of the Mac version of Civilization V: the main binary inside the app
bundle, `Civilization V.app/Contents/MacOS/Civilization V`. It is a module like `exe`,
`db` and `loc`, with the same layout.

## The binary

| | |
|---|---|
| Format | Mach-O, 64-bit executable, x86_64 (no fat/universal slices) |
| Origin | Aspyr's 64-bit port (its build paths say `Civ5_64bit`) |
| Compiler | Apple clang 10.0.0 (the binary carries `COMPILER=clang-10.0.0`), so Xcode 10 |
| C++ library | libc++ (`/usr/lib/libc++.1.dylib`) |
| SDK | macOS 10.14, minimum macOS 10.11.6 |
| Symbols | stripped: only the ~385 exported names are left |
| SHA-256 | `d56d6bfbc0ef517fcb7cbaff46c42d1bdfab809c084684045761bd9d85807ee9` |

Its `config.json` entry records these as `format`, `arch`, `toolchain` and `sha256`. The
Windows modules' `build_hash` is a PE-specific hash (`tools/setup_env.py build_hash`), so
the Mac entry has none until the tools can read Mach-O.

One binary covers what Windows splits in three: the database (`Database::Connection`,
`Database::Results`) and localization (`Localization::String`) code is linked into the
main binary, so there are no separate Mac modules for them. Lua is linked in too and is
out of scope, as SQLite, ICU and OpenSSL are on Windows.

The exported names are worth reading early: `Database::`, `Localization::`,
`FDataStream`, `FLua`, `FSerialization` and many `operator<<` / `operator>>` overloads for
game types. Demangled, they name functions the Windows exe has too.

### The rest of the bundle (out of scope)

| File | What it is |
|---|---|
| `libCvGameCoreDLL_DLL.dylib`, `..._Expansion1_DLL.dylib`, `..._Expansion2_DLL.dylib` | game logic, one per expansion; Firaxis released its source, as on Windows |
| `AppBundleExe` | a launcher (contains SDL) |
| `libsteam_api.dylib`, `gglibsteam_api.dylib`, `libMilesX64.dylib`, `libBinkMacx64.dylib`, `libtbb.dylib` | third-party libraries |

## Getting the binary without a Mac

SteamCMD can download another platform's files for a game you own. At its `Steam>`
prompt:

```
@sSteamCmdForcePlatformType macos
force_install_dir D:\civ5-mac
login <user>
app_update 8930 validate
```

Install into a folder of its own, never a drive's root or the Windows game's folder, and
keep it outside the repo. Like every game file, the binary and anything derived from it
never get committed.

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
| `names/` | readable names from other sources (the exported symbols, demangled) |
| `boundary_overrides.txt`, `scope_overrides.txt` | manual fixes, same format as the exe's |

Module ids must be letters only: `config.module_from_argv` reads a `mac:0x...` address
prefix only when the part before the colon is alphabetic.

## Plan

Each step names whether it needs a Mac (or the original Apple toolchain).

1. **Skeleton** (no Mac): this folder and the docs.
2. **Config entry** (binary needed, no Mac): the `mac` entry in `config.json`. Tools that
   loop over every module (`c5d setup`) skip modules whose `format` isn't `pe`.
3. **Mach-O reader** (binary needed, no Mac): `tools/binfmt.py` only reads PE. Add a
   `MachOImage` with the same interface as `PEImage` and an `open_image()` that picks the
   right one, then use it at every `PEImage(` call site. Give Mach-O a `build_hash` of its
   own and add it to the entry.
4. **Ghidra export** (binary needed, no Mac): `c5d --module mac analyze`, then
   `data/functions.csv`. Demangle the exported names into `names/`.
5. **Compiler** (needs Xcode 10): set up Apple clang 10.0.0 and find the flags (optimization
   level, `-fno-exceptions`/`-fno-rtti` or not, frame pointers). Then match one small
   function by hand, end to end, the same "Slice" step the exe started with. An upstream
   clang on Windows can emit Mach-O objects, but Apple's clang differs from upstream, so
   don't count on it for byte matches.
6. **Matching support** (needs Xcode 10): read Mach-O `.o` files and their relocations, and
   compile through the module's own compiler. `c5d build` (the hybrid exe), LTCG and the
   exception-handling tooling are MSVC-only: leave them out at first.

## Headers

`include/` is written for 32-bit MSVC. This build is 64-bit clang, so most layouts change:
pointers and `long` are 8 bytes, `wchar_t` is 4, names use Itanium mangling, vtables are
laid out differently (two destructor entries, for example), and the standard library is
libc++ instead of MSVC's, so every `std::` member has a different size. Expect most Mac
class declarations to live in `modules/mac/include/`, with `include/` shared only where a
declaration has no layout to get wrong (enums, free functions).
