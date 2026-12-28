#!/bin/sh
# Run with Retro68 tools on PATH and freshly generated CIncludes/glue.
set -eu
if [ "$#" -ne 3 ]; then
 echo "usage: sh tests/appearance_compile.sh GENERATED OUTPUT IMPORT_LIBRARIES" >&2
 exit 2
fi
generated=$1
output=$2
imports=$3
for required in CIncludes/Appearance.h CIncludes/Multiverse.h lib68k/libInterface.a; do
 if [ ! -f "$generated/$required" ]; then
  echo "missing generated artifact: $generated/$required" >&2
  exit 2
 fi
done
mkdir -p "$output"
for arch in m68k powerpc; do
 for lang in c c++; do
  if [ "$lang" = c ]; then std=c99; else std=c++11; fi
  for opt in 0 2; do
   stem="$output"/$arch-$lang-O$opt
   ${arch}-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Werror -Wno-misleading-indentation -I"$generated/CIncludes" -c tests/appearance_contract.c -o "$stem.o"
   ${arch}-apple-macos-objdump -dr "$stem.o" > "$stem.dis"
   for bad in APPEARANCE_REJECT_NARROW_STATUS APPEARANCE_REJECT_WIDE_PART; do
    if ${arch}-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Werror -Wno-misleading-indentation -I"$generated/CIncludes" -D$bad -c tests/appearance_contract.c -o "$stem-bad.o" > "$stem-$bad.log" 2>&1; then exit 1; fi
   done
   if [ "$arch" = powerpc ]; then
    powerpc-apple-macos-gcc "$stem.o" -L"$imports" -lAppearanceLib -o "$stem.pef"
   else
    m68k-apple-macos-gcc "$stem.o" "$generated/lib68k/libInterface.a" -o "$stem.bin"
   fi
  done
 done
done
echo 'appearance_compile: PASS (C99/C++11, m68k/PPC, O0/O2, negative signatures and links)'
