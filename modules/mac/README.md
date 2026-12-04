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

The tools only read PE files so far: `c5d setup` skips this module, and the entry in
`config.json` has no `build_hash` (that hash is PE-specific).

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
