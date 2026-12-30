#!/bin/sh
# Build build/miniaudio.h = upstream/miniaudio.h + every patch in patches/ (in order).
set -e
cd "$(dirname "$0")/.."
mkdir -p build
sha=$(cut -d' ' -f1 upstream/SHA256SUMS)
echo "$sha  upstream/miniaudio.h" | sha256sum -c - >/dev/null || { echo "upstream/miniaudio.h does not match upstream/SHA256SUMS"; exit 1; }
cp upstream/miniaudio.h build/miniaudio.h
for p in patches/*.patch; do
    echo "applying $(basename "$p")"
    patch --verbose -p1 -d build < "$p"
    echo "applied $(basename "$p")"
done
cp src/miniaudio.c build/miniaudio.c
