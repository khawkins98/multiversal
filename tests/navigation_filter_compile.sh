#!/bin/sh
# Run from the repository root with Retro68 tools on PATH and generated headers.
set -eu
if [ "$#" -ne 2 ]; then
    echo "usage: sh tests/navigation_filter_compile.sh GENERATED_CINCLUDES OUTPUT" >&2
    exit 2
fi
headers=$1
output=$2
mkdir -p "$output"
for target in m68k powerpc; do
    for language in c c++; do
        if [ "$language" = c ]; then standard=c99; else standard=c++11; fi
        for opt in 0 2; do
            stem=$output/$target-$language-O$opt
            for unit in navigation_filter_abi navigation_classic_filter navigation_callbacks navigation_invokers; do
                ${target}-apple-macos-gcc -x "$language" -std=$standard -O$opt -Wall -Wextra -Werror \
                    -Wno-misleading-indentation -I"$headers" -c tests/$unit.c -o "$stem-$unit.o"
                ${target}-apple-macos-objdump -dr "$stem-$unit.o" > "$stem-$unit.dis"
            done
            if ${target}-apple-macos-gcc -x "$language" -std=$standard -O$opt -Wall -Wextra -Werror \
                -Wno-misleading-indentation -DNAV_FILTER_REJECT_OLD_WIDTH -I"$headers" \
                -c tests/navigation_filter_abi.c -o "$stem-negative.o" > "$stem-negative.log" 2>&1; then
                echo "FAIL: old four-byte filter callback accepted" >&2
                exit 1
            fi
            if [ "$target" = m68k ]; then
                ruby - "$stem-navigation_filter_abi.dis" <<'RUBY'
text = File.read(ARGV.fetch(0))
body = text[/<NAVIGATIONFILTERABI>:\n(.*?)(?:\n\n|\z)/m, 1]
raise 'missing Pascal filter body' unless body
raise 'filter does not clean up 14 argument bytes' unless
  body.match?(/lea\s+%sp@\(14\),%sp/) || body.match?(/rtd\s+#14/)
RUBY
            fi
        done
    done
done
echo 'navigation_filter_compile: PASS (C/C++, m68k/PowerPC, O0/O2)'
