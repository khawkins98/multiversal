#!/bin/sh
# Run from the repository root. Retain generated artifacts in the given path.
set -eu
if [ "$#" -ne 1 ]; then
    echo "usage: sh tests/textedit_point_compile.sh OUTPUT_DIRECTORY" >&2
    exit 2
fi
output=$1
mkdir -p "$output"
output=$(cd "$output" && pwd)
docker run --rm --platform linux/amd64 \
    -v "$PWD:/src:ro" -v "$output:/results" -w /src \
    ghcr.io/autc04/retro68@sha256:e8b6cc8ac3c0cf26dcb299d5396cc7055c102b6bc46b67e2df960453af8ae92b \
    sh -c '
set -eu
export PATH=/Retro68-build/toolchain/bin:$PATH
ruby make-multiverse.rb -G CIncludes -o /results/generated > /results/generator.log 2>&1
for target in m68k powerpc; do
    for language in c c++; do
        for opt in 0 2; do
            stem=/results/$target-$language-O$opt
            for unit in textedit_point textedit_point_native; do
                ${target}-apple-macos-gcc -x $language -O$opt -Wall -Wextra -Werror \
                    -Wno-misleading-indentation -I/results/generated/CIncludes \
                    -c tests/$unit.c -o $stem-$unit.o
                ${target}-apple-macos-objdump -dr $stem-$unit.o > $stem-$unit.dis
            done
            ${target}-apple-macos-gcc $stem-textedit_point.o $stem-textedit_point_native.o -o $stem-linked
            if [ "$target" = m68k ]; then
                ${target}-apple-macos-gcc -x $language -O$opt -Werror \
                    -DTEXTEDIT_POINT_68K_ADDRESS -I/results/generated/CIncludes \
                    -c tests/textedit_point.c -o $stem-address.o
                if ${target}-apple-macos-gcc $stem-address.o $stem-textedit_point_native.o \
                    -o $stem-address-linked > $stem-address.log 2>&1; then
                    echo "FAIL: 68K inline-only address unexpectedly linked" >&2
                    exit 1
                fi
            fi
            if ${target}-apple-macos-gcc -x $language -O$opt -Werror \
                -DTEXTEDIT_POINT_REJECT_SCALAR -I/results/generated/CIncludes \
                -c tests/textedit_point.c -o /results/negative.o > $stem-negative.log 2>&1; then
                echo "FAIL: scalar result accepted for $target $language O$opt" >&2
                exit 1
            fi
        done
    done
done
echo "PASS: Point callers/native fixtures compile and link; scalar callers fail"
'
