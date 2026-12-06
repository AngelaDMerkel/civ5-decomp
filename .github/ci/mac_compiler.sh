#!/usr/bin/env bash
# Install only the compiler and headers used for matching into an isolated directory.
set -euo pipefail
dest=${1:?usage: mac_compiler.sh <destination> [local archive]}
archive_root=clang+llvm-7.0.0-x86_64-apple-darwin
digest=b3ad93c3d69dfd528df9c5bb1a434367babb8f3baea47fbb99bf49f1b03c94ca
mkdir -p "$(dirname "$dest")"
work=$(mktemp -d "$(dirname "$dest")/.mac-compiler.XXXXXXXX")
trap 'rm -rf "$work"' EXIT
archive=${2:-"$work/clang.tar.xz"}
if [ "$#" -lt 2 ]; then
    curl --fail --show-error --silent --location --retry 2 \
        "https://releases.llvm.org/7.0.0/${archive_root}.tar.xz" --output "$archive"
fi
echo "$digest  $archive" | shasum -a 256 -c -
tar -xf "$archive" -C "$work" "$archive_root/bin/clang-7" "$archive_root/bin/clang" \
    "$archive_root/bin/clang++" "$archive_root/include/c++/v1" "$archive_root/lib/clang/7.0.0/include"
if [ -e "$dest" ]; then
    echo "Destination already exists: $dest" >&2
    exit 1
fi
mv "$work/$archive_root" "$dest"
