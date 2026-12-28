#!/bin/sh
set -eu
if [ "$#" -ne 3 ]; then
 echo "usage: sh tests/folder_constants_compile.sh GENERATED OUTPUT IMPORTS" >&2
 exit 2
fi
generated=$1
output=$2
imports=$3
test -s "$generated/CIncludes/Folders.h"
test -s "$generated/lib68k/libInterface.a"
mkdir -p "$output"
for arch in m68k powerpc; do
 for lang in c c++; do
  if [ "$lang" = c ]; then std=c99; else std=c++11; fi
  for opt in 0 2; do
   stem="$output"/$arch-$lang-O$opt
   ${arch}-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Werror -Wno-misleading-indentation -I"$generated"/CIncludes -c tests/folder_constants.c -o "$stem.o"
   test -s "$stem.o"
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
echo 'folder_constants_compile: PASS (C99/C++11 O0/O2 68K/PPC and actual FindFolder links)'
