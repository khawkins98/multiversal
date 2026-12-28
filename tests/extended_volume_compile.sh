#!/bin/sh
# Use freshly generated headers and native glue with Retro68 tools on PATH.
set -eu
if [ "$#" -ne 3 ]; then
 echo "usage: sh tests/extended_volume_compile.sh GENERATED OUTPUT IMPORTS" >&2
 exit 2
fi
generated=$1
output=$2
imports=$3
test -s "$generated/CIncludes/Files.h"
test -s "$generated/lib68k/libInterface.a"
mkdir -p "$output"
m68k-apple-macos-objdump -dr "$generated/obj/FileMgr.o" > "$output/m68k-glue.dis"
grep -q '<PBXGETVOLINFOSYNC>' "$output/m68k-glue.dis"
grep -q 'moveq #18,%d0' "$output/m68k-glue.dis"
grep -q 'a060' "$output/m68k-glue.dis"
for arch in m68k powerpc; do
 for lang in c c++; do
  if [ "$lang" = c ]; then std=c99; else std=c++11; fi
  for opt in 0 2; do
   stem="$output"/$arch-$lang-O$opt
   ${arch}-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Werror -Wno-misleading-indentation -I"$generated"/CIncludes -c tests/extended_volume.c -o "$stem.o"
   test -s "$stem.o"
   ${arch}-apple-macos-objdump -dr "$stem.o" > "$stem.dis"
   if [ "$arch" = m68k ] && [ "$opt" = 2 ]; then
    grep -q 'moveq #18,%d0' "$stem.dis"
    grep -q 'a060' "$stem.dis"
    grep -q '%a0' "$stem.dis"
   elif [ "$arch" = powerpc ]; then
    grep -q '\.PBXGetVolInfoSync' "$stem.dis"
   fi
   for bad in REJECT_WIDE_RETURN REJECT_CONST_INPUT; do
    if ${arch}-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Werror -Wno-misleading-indentation -I"$generated"/CIncludes -D$bad -c tests/extended_volume.c -o "$stem-bad.o" > "$stem-$bad.log" 2>&1; then exit 1; fi
   done
   if [ "$arch" = powerpc ]; then
    powerpc-apple-macos-gcc "$stem.o" -L"$imports" -lInterfaceLib -o "$stem.pef"
    test -s "$stem.pef"
   else
    m68k-apple-macos-gcc "$stem.o" "$generated"/lib68k/libInterface.a -o "$stem.bin"
    test -s "$stem.bin"
   fi
  done
 done
done
echo 'extended_volume_compile: PASS (C99/C++11 O0/O2 68K/PPC, signatures, layouts, direct and retained indirect links)'
