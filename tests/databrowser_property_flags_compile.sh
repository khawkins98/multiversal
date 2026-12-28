#!/bin/sh
set -eu
if [ "$#" -ne 2 ]; then echo "usage: sh tests/databrowser_property_flags_compile.sh GENERATED OUTPUT" >&2; exit 2; fi
generated=$1
output=$2
mkdir -p "$output"
for lang in c c++; do
 if [ "$lang" = c ]; then std=c11; else std=c++11; fi
 for opt in 0 2; do
  stem="$output/$lang-O$opt"
  powerpc-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Werror -Wno-misleading-indentation -DTARGET_API_MAC_CARBON=1 -I"$generated/CIncludes" -c tests/databrowser_property_flags.c -o "$stem.o"
  for reject in classic m68k; do
   if [ "$reject" = classic ]; then compiler=powerpc-apple-macos-gcc; carbon=0; else compiler=m68k-apple-macos-gcc; carbon=1; fi
   if $compiler -x "$lang" -std=$std -Werror -Wno-misleading-indentation -DTARGET_API_MAC_CARBON=$carbon -I"$generated/CIncludes" -c tests/databrowser_property_flags.c -o "$stem-rejected.o" > "$stem-rejected.log" 2>&1; then
    echo 'unexpected flags outside PPC Carbon CFM' >&2; exit 1
   fi
   grep kDataBrowserListViewSortableColumn "$stem-rejected.log" >/dev/null
  done
 done
done
echo 'databrowser_property_flags_compile: PASS (C11/C++11 O0/O2, guards and public values)'
