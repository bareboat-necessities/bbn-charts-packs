#!/bin/bash
# Copyright (c) 2026 Mikhail Grushinskiy
# Build a pinned static importer dependency on Debian Trixie.
set -euo pipefail
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
cd "$work"
curl --fail --location --retry 3 --proto '=https' --proto-redir '=https' \
    https://flaterco.com/files/xtide/libtcd-2.2.7-r3.tar.xz -o src.tar.xz
echo 'e1dde9aafb771eab57c676a99b4b79d61c6800990a0e72782bc20057a8a2d877  src.tar.xz' | sha256sum -c -
tar -xJf src.tar.xz
cd libtcd-2.2.7
./configure --prefix="${1:-/usr/local}" --disable-shared
make -j2
make install
