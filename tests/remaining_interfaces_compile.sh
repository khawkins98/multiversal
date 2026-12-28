#!/bin/sh
# Run with Retro68 tools on PATH and freshly generated CIncludes/glue.
set -eu
if [ "$#" -ne 3 ]; then
 echo "usage: sh tests/remaining_interfaces_compile.sh GENERATED OUTPUT IMPORT_LIBRARIES" >&2
 exit 2
fi
generated=$1
output=$2
imports=$3
for required in CIncludes/Windows.h CIncludes/Icons.h CIncludes/AEObjects.h CIncludes/Multiverse.h src/WindowMgr.c src/Iconutil.c src/AEObjects.c obj/WindowMgr.o obj/Iconutil.o obj/AEObjects.o lib68k/libInterface.a; do
 if [ ! -s "$generated/$required" ]; then
  echo "missing generated artifact: $generated/$required" >&2
  exit 2
 fi
done
mkdir -p "$output"
for group in windows icons objects; do
 case $group in windows) library=WindowsLib;; icons) library=IconServicesLib;; objects) library=ObjectSupportLib;; esac
 for arch in m68k powerpc; do
 for lang in c c++; do
  if [ "$lang" = c ]; then std=c99; else std=c++11; fi
  for opt in 0 2; do
   stem="$output"/$group-$arch-$lang-O$opt
   ${arch}-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Werror -Wno-misleading-indentation -I"$generated/CIncludes" -c tests/${group}_contract.c -o "$stem.o"
   test -s "$stem.o"
   ${arch}-apple-macos-objdump -dr "$stem.o" > "$stem.dis"
   bad_cases=REJECT_SIGNATURE
   if [ "$group" = icons ]; then bad_cases="$bad_cases REJECT_OPAQUE"; fi
   for bad in $bad_cases; do
    if ${arch}-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Werror -Wno-misleading-indentation -I"$generated/CIncludes" -D$bad -c tests/${group}_contract.c -o "$stem-bad.o" > "$stem-$bad.log" 2>&1; then exit 1; fi
   done
   if [ "$arch" = powerpc ]; then
    powerpc-apple-macos-gcc "$stem.o" -L"$imports" -l$library -o "$stem.pef"
    test -s "$stem.pef"
   else
    m68k-apple-macos-gcc "$stem.o" "$generated/lib68k/libInterface.a" -o "$stem.bin"
    test -s "$stem.bin"
   fi
  done
 done
done
done
echo 'remaining_interfaces_compile: PASS (C99/C++11, m68k/PPC, O0/O2, negative signatures and links)'
