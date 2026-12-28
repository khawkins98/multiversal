#!/bin/sh
# Run with immutable Retro68 tools on PATH and freshly generated CIncludes.
set -eu
if [ "$#" -ne 2 ]; then
 echo 'usage: sh tests/lowmem_carrier_compile.sh GENERATED OUTPUT' >&2
 exit 2
fi
generated=$1
output=$2
for required in CIncludes/Quickdraw.h CIncludes/Multiverse.h; do
 test -f "$generated/$required" || exit 2
done
mkdir -p "$output"
for arch in m68k powerpc; do
 for lang in c c++; do
  if [ "$lang" = c ]; then std=c99; else std=c++11; fi
  for opt in 0 2; do
   stem="$output/$arch-$lang-O$opt"
   ${arch}-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Warray-bounds=2 -Werror -Wno-misleading-indentation -I"$generated/CIncludes" -S tests/lowmem_carrier.c -o "$stem.s"
   test -s "$stem.s"
  done
 done
done
if m68k-apple-macos-gcc -std=c99 -O2 -Wall -Wextra -Warray-bounds=2 -Werror -Wno-misleading-indentation -I"$generated/CIncludes" -DLOWMEM_BASELINE_ACCESS -c tests/lowmem_carrier.c -o "$output/baseline.o" > "$output/baseline.log" 2>&1; then
 echo 'baseline unexpectedly compiled without the original bounds failure' >&2
 exit 1
fi
grep 'Werror=array-bounds' "$output/baseline.log" >/dev/null
echo 'lowmem_carrier_compile: PASS (C99/C++11 m68k/PPC O0/O2, array bounds warnings as errors)'
