#!/bin/sh
# Run for each Ruby generator environment and both normal/perturbed outputs.
set -eu
if [ "$#" -ne 2 ]; then
    echo "usage: sh tests/full_header_compile.sh GENERATED_CINCLUDES OUTPUT" >&2
    exit 2
fi
headers=$1
output=$2
test -f "$headers/Multiverse.h"
mkdir -p "$output"
for target in m68k powerpc; do
    for language in c c++; do
        if [ "$language" = c ]; then standard=c99; else standard=c++11; fi
        for opt in 0 2; do
            ${target}-apple-macos-gcc -x "$language" -std=$standard -O$opt \
                -Wall -Wextra -Werror -Wno-misleading-indentation \
                -I"$headers" -c tests/full_header.c \
                -o "$output/$target-$language-O$opt.o"
        done
    done
done
echo 'full_header_compile: PASS (C99/C++11, m68k/PowerPC, O0/O2)'
