#!/bin/sh
# Usage: tools/update-upstream.sh <tag>          fetch that upstream tag and re-check the patch stack against it
#        tools/update-upstream.sh --file <path>  same, but using a local header (offline / testing)
# For each patch, in order, reports: APPLIES (keep), ALREADY UPSTREAM (drop it), or CONFLICT (needs a manual rebase).
# It never modifies upstream/ or patches/; it only reports. Copy the new header over upstream/ yourself once happy.
set -e
cd "$(dirname "$0")/.."
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
if [ "$1" = "--file" ]; then cp "$2" "$work/miniaudio.h"; label="$2"
else curl -fsSL "https://raw.githubusercontent.com/mackron/miniaudio/$1/miniaudio.h" -o "$work/miniaudio.h"; label="tag $1"; fi
echo "Checking patch stack against upstream ($label); header version: $(sed -n 3p "$work/miniaudio.h")"
for p in patches/*.patch; do
    n=$(basename "$p")
    if patch -s -p1 --dry-run -d "$work" < "$p" >/dev/null 2>&1; then patch -s -p1 -d "$work" < "$p"; echo "  APPLIES           $n"
    elif patch -s -R -p1 --dry-run -d "$work" < "$p" >/dev/null 2>&1; then echo "  ALREADY UPSTREAM  $n  (safe to delete)"
    else echo "  CONFLICT          $n  (rebase this patch by hand)"; fi
done
