#!/bin/sh
# Run with Retro68 tools on PATH and freshly generated CIncludes.
set -eu
if [ "$#" -ne 3 ]; then
 echo "usage: sh tests/url_access_compile.sh GENERATED OUTPUT IMPORT_LIBRARIES" >&2
 exit 2
fi
generated=$1
output=$2
imports=$3
test -s "$generated/CIncludes/URLAccess.h"
mkdir -p "$output"
for lang in c c++; do
 if [ "$lang" = c ]; then std=c99; else std=c++11; fi
 for opt in 0 2; do
  stem="$output/url-access-$lang-O$opt"
  powerpc-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Werror -isystem "$generated/CIncludes" -c tests/url_access_contract.c -o "$stem.o"
  powerpc-apple-macos-gcc "$stem.o" -L"$imports" -lURLAccessLib -o "$stem.xcoff"
  MakePEF "$stem.xcoff" -o "$stem.pef"
  test -s "$stem.pef"
  python3 tests/url_access_pef_imports.py "$stem.pef"
  for bad in REJECT_SIGNATURE REJECT_OPAQUE; do
   if powerpc-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Werror -isystem "$generated/CIncludes" -D$bad -c tests/url_access_contract.c -o "$stem-bad.o" > "$stem-$bad.log" 2>&1; then
    echo "unexpected acceptance: $bad" >&2
    exit 1
   fi
  done
  # References to all ten entry points must be unavailable to a 68K caller.
  if m68k-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Werror -isystem "$generated/CIncludes" -c tests/url_access_contract.c -o "$stem-68k.o" > "$stem-68k.log" 2>&1; then
   echo 'unexpected 68K URL Access declarations' >&2
   exit 1
  fi
  for symbol in URLNewReference URLOpen URLIdle URLGetDataAvailable URLGetBuffer URLReleaseBuffer URLGetCurrentState URLGetError URLAbort URLDisposeReference; do
   if ! grep "$symbol" "$stem-68k.log" >/dev/null; then
    echo "missing 68K rejection diagnostic: $symbol" >&2
    exit 1
   fi
  done
 done
done
echo 'url_access_compile: PASS (PPC C99/C++11 O0/O2 links, negative signature/opacity/68K)'
