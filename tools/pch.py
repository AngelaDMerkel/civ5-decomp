"""Precompiled headers for files that the original compiled through one.

VC++ 2008 does not inline the members of the C++ library's exported templates
(std::string's c_str and size, the streams' rdbuf and fail, ...) when their
headers come from a precompiled header: it calls msvcp90's copies instead. It
still inlines everything else. Much of the original was built that way, so a
file whose code calls those members through msvcp90 matches only through a PCH.

A file opts in with a line in its first 40 lines:

    // c5d-pch: stdio.h string

The headers are included in that order (<...> unless given in quotes). The PCH is
built once per header list and flag set, from the file's own flags, and the file
is then compiled with /FI + /Yu. A /GL PCH's object has to be linked in too, so
apply() returns it for the LTCG link.
"""
import hashlib
import os
import subprocess
import threading
from pathlib import Path

DIRECTIVE = "c5d-pch:"
HEADER = "c5dpch.h"
_lock = threading.Lock()


def headers_for(src):
    """The header list from the file's `// c5d-pch:` line, or [] when it has none."""
    try:
        head = Path(src).read_text(errors="replace").splitlines()[:40]
    except OSError:
        return []
    for line in head:
        if DIRECTIVE in line:
            return line.split(DIRECTIVE, 1)[1].split()
    return []


def _include(name):
    return f"#include {name}" if name[:1] in '"<' else f"#include <{name}>"


def apply(src, flags, build_root, compiler, tool_cmd, env, winpath, digest=""):
    """(flags to compile `src` with, PCH object to link or None). Builds the PCH under
    build_root on first use. `digest` names the project headers' state, so a PCH that
    includes project headers is rebuilt when they change."""
    headers = headers_for(src)
    if not headers:
        return list(flags), None
    key = hashlib.sha1("\0".join([*headers, "|", *flags, "|", str(compiler), digest])
                       .encode()).hexdigest()[:16]
    out = Path(build_root) / key
    pch, obj = out / "c5dpch.pch", out / "c5dpch.obj"
    with _lock:
        if not (pch.exists() and obj.exists()):
            _build(out, headers, flags, compiler, tool_cmd, env, winpath)
    # objects compiled through this PCH are cached under its contents: a rebuilt PCH
    # (CI doesn't keep build/pch) must not be linked with objects made from an older one
    import objcache
    objcache.register_pch(winpath(pch), (pch, obj))
    return [*flags, f"/I{winpath(out)}", f"/FI{HEADER}", f"/Yu{HEADER}",
            f"/Fp{winpath(pch)}"], obj


def _build(out, headers, flags, compiler, tool_cmd, env, winpath):
    out.mkdir(parents=True, exist_ok=True)
    (out / HEADER).write_text("\n".join(_include(h) for h in headers) + "\n")
    (out / "c5dpch.cpp").write_text(f'#include "{HEADER}"\n')
    tag = f"{os.getpid()}.{threading.get_ident()}"
    tmp_pch, tmp_obj = out / f"c5dpch.{tag}.pch", out / f"c5dpch.{tag}.obj"
    cmd = [*tool_cmd(compiler), *flags, f"/Yc{HEADER}", f"/Fp{winpath(tmp_pch)}",
           f"/Fo{winpath(tmp_obj)}", winpath(out / "c5dpch.cpp")]
    r = subprocess.run(cmd, capture_output=True, text=True, env=env, cwd=out)
    if r.returncode != 0:
        tmp_pch.unlink(missing_ok=True)
        tmp_obj.unlink(missing_ok=True)
        raise RuntimeError(f"PCH build failed ({' '.join(headers)}):\n{r.stdout}{r.stderr}")
    for tmp, final in ((tmp_pch, out / "c5dpch.pch"), (tmp_obj, out / "c5dpch.obj")):
        try:
            os.replace(tmp, final)
        except OSError:                  # another worker built it first
            tmp.unlink(missing_ok=True)
