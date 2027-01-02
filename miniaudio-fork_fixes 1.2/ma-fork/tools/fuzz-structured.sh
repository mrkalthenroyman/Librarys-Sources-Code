#!/bin/bash
# Structure-aware fuzzing of the WAV (+metadata API), FLAC (+metadata API) and MP3 parsers, upstream 0.11.26 vs the patched stack, same seeds.
# usage: tools/fuzz-structured.sh <seed-dir> [iterations]   (seed-dir holds *.wav *.flac *.mp3; see README for how the seeds were made)
set -u
cd "$(dirname "$0")/.."; tools/apply-patches.sh > /dev/null
SEEDS=${1:?seed dir}; IT=${2:-2000}
mkdir -p build/fz/up && cp upstream/miniaudio.h build/fz/up/miniaudio.h
F="-std=gnu99 -g -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer -DMINIAUDIO_IMPLEMENTATION"
for k in wav flac mp3; do
  gcc $F -Ibuild/fz/up tests/fuzz_${k}_structured.c -o build/fz/${k}_up -lpthread -lm -ldl || exit 1
  gcc $F -Ibuild      tests/fuzz_${k}_structured.c -o build/fz/${k}_patched -lpthread -lm -ldl || exit 1
done
# An allocation above 256 MB is treated as a failure: a tiny file must not be able to request gigabytes (the dr_wav metadata issue fixed by patch 0001).
export ASAN_OPTIONS=abort_on_error=1:detect_leaks=0:allocator_may_return_null=0:max_allocation_size_mb=256 UBSAN_OPTIONS=halt_on_error=1:abort_on_error=1
printf "%-22s %-7s %-28s %s\n" file target upstream patched
for k in wav flac mp3; do for f in $SEEDS/*.$k; do for t in 0 1; do
  u=$(timeout 250 build/fz/${k}_up $f $IT $t 7 2>/dev/null | sed 's/.*iters=[0-9]* //'); p=$(timeout 250 build/fz/${k}_patched $f $IT $t 7 2>/dev/null | sed 's/.*iters=[0-9]* //')
  printf "%-22s %-7s %-28s %s\n" "$(basename $f)" $t "$u" "$p"
done; done; done
