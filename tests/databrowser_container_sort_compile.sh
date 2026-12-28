#!/bin/sh
set -eu
if [ "$#" -ne 2 ]; then echo "usage: sh tests/databrowser_container_sort_compile.sh GENERATED OUTPUT" >&2; exit 2; fi
generated=$1
output=$2
mkdir -p "$output"
for lang in c c++; do
 if [ "$lang" = c ]; then std=c11; else std=c++11; fi
 for opt in 0 2; do
  stem="$output/$lang-O$opt"
  powerpc-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Werror -Wno-misleading-indentation -DTARGET_API_MAC_CARBON=1 -I"$generated/CIncludes" -c tests/databrowser_container_sort_contract.c -o "$stem.o"
  powerpc-apple-macos-gcc "$stem.o" -lCarbonLib -o "$stem.xcoff"
  MakePEF "$stem.xcoff" -o "$stem.pef"
  python3 tests/databrowser_container_sort_pef_imports.py "$stem.pef"
  for reject in classic m68k; do
   if [ "$reject" = classic ]; then compiler=powerpc-apple-macos-gcc; carbon=0; else compiler=m68k-apple-macos-gcc; carbon=1; fi
   if $compiler -x "$lang" -std=$std -Werror -Wno-misleading-indentation -DTARGET_API_MAC_CARBON=$carbon -I"$generated/CIncludes" -c tests/databrowser_container_sort_contract.c -o "$stem-rejected.o" > "$stem-rejected.log" 2>&1; then
    echo 'unexpected declarations outside PPC Carbon CFM' >&2; exit 1
   fi
   grep SortDataBrowserContainer "$stem-rejected.log" >/dev/null
  done
 done
done
