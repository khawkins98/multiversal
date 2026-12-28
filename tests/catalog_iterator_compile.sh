#!/bin/sh
set -eu
if [ "$#" -ne 2 ]; then echo "usage: sh tests/catalog_iterator_compile.sh GENERATED OUTPUT" >&2; exit 2; fi
generated=$1
output=$2
mkdir -p "$output"
for carbon in 0 1; do
 if [ "$carbon" = 1 ]; then library=CarbonLib; else library=InterfaceLib; fi
 for lang in c c++; do
  if [ "$lang" = c ]; then std=c11; else std=c++11; fi
  for opt in 0 2; do
   stem="$output/$library-$lang-O$opt"
   powerpc-apple-macos-gcc -x "$lang" -std=$std -O$opt -Wall -Wextra -Werror -Wno-misleading-indentation -DTARGET_API_MAC_CARBON=$carbon -I"$generated/CIncludes" -c tests/catalog_iterator_contract.c -o "$stem.o"
   powerpc-apple-macos-gcc "$stem.o" -l"$library" -o "$stem.xcoff"
   MakePEF "$stem.xcoff" -o "$stem.pef"
   python3 tests/catalog_pef_imports.py "$library" "$stem.pef"
   if m68k-apple-macos-gcc -x "$lang" -std=$std -Werror -Wno-misleading-indentation -DTARGET_API_MAC_CARBON=$carbon -I"$generated/CIncludes" -c tests/catalog_iterator_contract.c -o "$stem-rejected.o" > "$stem-rejected.log" 2>&1; then
    echo 'unexpected declarations outside PowerPC CFM' >&2; exit 1
   fi
   grep FSGetCatalogInfoBulk "$stem-rejected.log" >/dev/null
  done
 done
done
