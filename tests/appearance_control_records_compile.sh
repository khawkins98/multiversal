#!/bin/sh
# Validate freshly generated headers with Retro68 compilers on PATH.
set -eu
if [ "$#" -ne 2 ]; then
 echo "usage: sh tests/appearance_control_records_compile.sh GENERATED OUTPUT" >&2
 exit 2
fi
generated=$1
output=$2
test -s "$generated/CIncludes/Multiverse.h"
mkdir -p "$output"
for arch in m68k powerpc; do
 for lang in c c++; do
  if [ "$lang" = c ]; then std=c11; else std=c++11; fi
  for opt in 0 2; do
   ${arch}-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Werror -Wno-misleading-indentation -I"$generated/CIncludes" -c tests/appearance_control_records.c -o "$output/$arch-$lang-O$opt.o"
  done
 done
done
echo 'appearance_control_records_compile: PASS (C11/C++11, m68k/PPC, O0/O2)'
