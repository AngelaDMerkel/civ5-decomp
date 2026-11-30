#!/usr/bin/env bash
# Download Visual C++ 2005 SP1's C/C++ compiler (cl 14.00.50727.762), which the exe's
# statically linked OpenSSL was built with (docs/openssl-rebuild.md), and unpack it to $1:
#   $1/VC/{Bin,INCLUDE,LIB}
#   $1/VC/Bin/Microsoft.VC80.CRT/   the C runtime cl.exe loads (msvcr80.dll ...), as a private
#                                   side-by-side assembly, so Wine needs nothing installed
# Nothing is redistributed: the file is Microsoft's "Windows SDK for Vista, Feb 2007 Update"
# DVD image (or the Wayback Machine's copy of Microsoft's own URL), checked against its
# SHA-256. Only the x86 compiler MSI and the runtime cab are taken from it.
# Needs curl, 7z (p7zip-full) and msiextract (msitools).
set -euo pipefail
dest=${1:?usage: vc2005.sh DEST}
sha=f544c8ec782921a64ffed4b41206aa3d6e16d0cf47c78a5bc26308ae0c2251ea
ms=https://download.microsoft.com/download/4/2/6/42684501-9ec5-43dd-9dfe-c8c9dfa6a66f/6.1.6000.16384.10.WindowsSDK_Vista_Feb2007Update_rtm.DVD.Rel.iso
wayback=https://web.archive.org/web/2020id_/$ms

work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
for url in "$ms" "$wayback"; do
  if curl -fsSL --retry 4 --retry-delay 15 -o "$work/sdk.iso" "$url" &&
     echo "$sha  $work/sdk.iso" | sha256sum -c --quiet; then
    echo "downloaded and verified: $url"
    break
  fi
  rm -f "$work/sdk.iso"
done
[ -f "$work/sdk.iso" ] || { echo "could not download a verified Windows SDK (Vista, Feb 2007) ISO" >&2; exit 1; }

# the compiler MSIs with all their cabs (the headers cab has no X86 in its name; msiextract
# wants every cab the MSI lists), and the C runtime cab
7z x -y -o"$work/iso" "$work/sdk.iso" "Setup/WinSDKCompiler*" \
  "Setup/WinSDK-WinSDK_BIN_VC8_Runtime_X86_CRT-common.0.cab" >/dev/null
rm -f "$work/sdk.iso"
mkdir "$work/x"
(cd "$work/iso/Setup" && msiextract -C "$work/x" WinSDKCompiler-x86.msi >/dev/null)
cl=$(find "$work/x" -type f -iname cl.exe | grep -i '/vc/bin/cl\.exe$' | head -1)
[ -n "$cl" ] || { echo "cl.exe not found in the MSI" >&2; find "$work/x" -maxdepth 8 -type d | head -40 >&2; exit 1; }
mkdir -p "$dest"
cp -r "$(dirname "$(dirname "$cl")")" "$dest/VC"
bin=$(dirname "$(find "$dest/VC" -maxdepth 2 -type f -iname cl.exe | head -1)")
# only the x86 compiler is used: drop the cross compilers and 64-bit libraries
find "$dest/VC" -maxdepth 2 -type d \( -iname 'x86_amd64' -o -iname 'x86_ia64' -o -iname 'amd64' -o -iname 'ia64' \) \
  -exec rm -rf {} +

# msvcr80/msvcp80/msvcm80 as the private assembly cl.exe's manifest asks for
mkdir "$work/crt"
7z x -y -o"$work/crt" "$work/iso/Setup/WinSDK-WinSDK_BIN_VC8_Runtime_X86_CRT-common.0.cab" >/dev/null
crt="$bin/Microsoft.VC80.CRT"
mkdir -p "$crt"
for dll in msvcr80 msvcp80 msvcm80; do
  f=$(find "$work/crt" -maxdepth 1 -type f -name "$dll.dll.8.0.50727.762.*" | sort | head -1)
  [ -n "$f" ] || { echo "$dll.dll not found in the runtime cab" >&2; ls "$work/crt" >&2; exit 1; }
  cp "$f" "$crt/$dll.dll"
done
cat > "$crt/Microsoft.VC80.CRT.manifest" <<'XML'
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
  <assemblyIdentity type="win32" name="Microsoft.VC80.CRT" version="8.0.50608.0" processorArchitecture="x86" publicKeyToken="1fc8b3b9a1e18e3b"/>
  <file name="msvcr80.dll"/>
  <file name="msvcp80.dll"/>
  <file name="msvcm80.dll"/>
</assembly>
XML

for f in cl.exe c1.dll c2.dll mspdb80.dll; do
  find "$bin" -maxdepth 1 -type f -iname "$f" | grep -q . || { echo "missing $f in $bin" >&2; exit 1; }
done
find "$dest/VC" -maxdepth 2 -type f -iname stdio.h | grep -q . || { echo "CRT headers missing" >&2; exit 1; }
echo "$bin"
du -sh "$dest"
