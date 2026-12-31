#!/usr/bin/env bash
# Native MSYS2 UCRT64 atomic capability probe for miniaudio ma-fork.
# Run from any directory with: bash tools/run-atomic-capabilities-ucrt64.sh

set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "$0")" && pwd)"
MA_FORK_DIR="$(cd -- "$SCRIPT_DIR/.." && pwd)"
cd "$MA_FORK_DIR"

if [[ "${MSYSTEM:-}" != "UCRT64" ]]; then
    printf "ERROR: Open the MSYS2 UCRT64 shell first. MSYSTEM=%s\n" "${MSYSTEM:-<unset>}" >&2
    exit 2
fi

for tool in gcc patch sha256sum tee pacman; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        printf "ERROR: Required command not found: %s\n" "$tool" >&2
        exit 2
    fi
done

if ! pacman -Qq mingw-w64-ucrt-x86_64-libatomic >/dev/null 2>&1; then
    printf '%s\n' \
        "ERROR: MSYS2 UCRT64 libatomic package is not installed." \
        "Install it with:" \
        "  pacman -S --needed mingw-w64-ucrt-x86_64-libatomic" >&2
    exit 2
fi

mkdir -p build

printf "%s\n" "=== Environment ==="
printf "MSYSTEM=%s\n" "$MSYSTEM"
uname -a
gcc --version
printf "GCC target: "
gcc -dumpmachine
printf "libatomic archive: "
gcc -print-file-name=libatomic.a

printf "\n%s\n" "=== Verify immutable upstream ==="
sha256sum -c upstream/SHA256SUMS

printf "\n%s\n" "=== Generate patched header from upstream + Patch 0001..0027 ==="
sh tools/apply-patches.sh

printf "\n%s\n" "=== Build atomic capability probe ==="
gcc -std=gnu99 -g -O1 \
    -Wall -Wextra -Wpedantic \
    -Ibuild -Iext \
    tests/atomic_capabilities.c \
    -o build/atomic_capabilities.exe \
    -lm -latomic

printf "\n%s\n" "=== Native Windows UCRT64 runtime result ==="
./build/atomic_capabilities.exe | tee build/atomic-capabilities-ucrt64.txt

printf "\n%s\n" "=== Saved report ==="
printf "%s\n" "build/atomic-capabilities-ucrt64.txt"
