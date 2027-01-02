#!/bin/bash
# Cross-compile and run the portable test suites under qemu-user on other CPU architectures.
# usage: tools/cross-test.sh [arch ...]     arches: aarch64 armhf armhf-neon s390x(big-endian) riscv64 i386(native 32-bit)  (default: all available)
# Needs: gcc-<arch>-linux-gnu, qemu-user; for i386 libc6-dev-i386. Uses EXT_TEST_QUICK because emulation is 10-30x slower.
set -u
cd "$(dirname "$0")/.."; tools/apply-patches.sh > /dev/null; mkdir -p build/xarch
ARCHES=("$@"); [ ${#ARCHES[@]} -eq 0 ] && ARCHES=(aarch64 armhf-neon s390x riscv64 i386)
cc_for()   { case $1 in aarch64) echo aarch64-linux-gnu-gcc;; armhf|armhf-neon) echo "arm-linux-gnueabihf-gcc$([ $1 = armhf-neon ] && echo ' -mfpu=neon -mfloat-abi=hard')";; s390x) echo s390x-linux-gnu-gcc;; riscv64) echo riscv64-linux-gnu-gcc;; i386) echo "gcc -m32";; esac; }
run_for()  { case $1 in aarch64) echo qemu-aarch64;; armhf|armhf-neon) echo qemu-arm;; s390x) echo qemu-s390x;; riscv64) echo qemu-riscv64;; i386) echo "";; esac; }
TESTS=${TESTS:-"smoke convert_props ext_nodes_test ext_binaural_test"}   # ext_resampler_test takes ~2-4 minutes per emulated arch: add it via TESTS=
for a in "${ARCHES[@]}"; do
  CC=$(cc_for $a); RUN=$(run_for $a); [ -z "$CC" ] && { echo "unknown arch $a"; continue; }
  set -- $CC; command -v $1 > /dev/null || { echo "[$a] compiler $1 not installed, skipped"; continue; }
  STATIC="-static"; EXTRA=""; [ $a = i386 ] && { STATIC=""; EXTRA="-I/usr/include/x86_64-linux-gnu"; }   # -m32 needs the multiarch asm/ headers on Debian/Ubuntu
  for t in $TESTS; do
    $CC -std=gnu99 -O1 -DEXT_TEST_QUICK $STATIC $EXTRA -DMA_ENABLE_ONLY_SPECIFIC_BACKENDS -DMA_ENABLE_NULL -DMA_ENABLE_CUSTOM -Ibuild -Iext tests/$t.c src/ma_ext.c build/miniaudio.c -o build/xarch/${t}_$a -lpthread -lm $([ $a = i386 ] && echo -ldl) 2> build/xarch/${t}_$a.log || { echo "[$a] $t: BUILD FAILED"; continue; }
    out=$(timeout 280 $RUN build/xarch/${t}_$a 2>&1); rc=$?
    echo "[$a] $t: exit=$rc  $(echo "$out" | grep -E 'checks,|ALL PASSED' | tail -1)"
  done
done
