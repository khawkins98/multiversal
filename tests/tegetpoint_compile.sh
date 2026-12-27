#!/bin/sh
# Cross-compile the documented Point API against baseline and patched headers.
# Requires Docker and Git; no proprietary SDK or guest media is used.
set -eu
root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
base=0b3806c82e2b5a7347c99f7fdf35de890e285ac4
image=ghcr.io/autc04/retro68@sha256:e8b6cc8ac3c0cf26dcb299d5396cc7055c102b6bc46b67e2df960453af8ae92b
work=$(mktemp -d "${TMPDIR:-/tmp}/tegetpoint-compile.XXXXXX")
trap 'rm -rf "$work"' EXIT HUP INT TERM
mkdir "$work/baseline"
git -C "$root" archive "$base" > "$work/baseline.tar"
tar -xf "$work/baseline.tar" -C "$work/baseline"
echo "Compiler: $image"
docker run --rm --platform linux/amd64 \
  -v "$root:/src:ro" -v "$work:/work" "$image" sh -eu -c '
  cd /work/baseline
  ruby make-multiverse.rb -G CIncludes -o /work/out-baseline > /work/baseline.log
  cd /src
  ruby make-multiverse.rb -G CIncludes -o /work/out-current > /work/current.log
  for arch in m68k powerpc; do
    cc=/Retro68-build/toolchain/bin/$arch-apple-macos-gcc
    if "$cc" -Werror -O2 -I/work/out-baseline/CIncludes -S \
        tests/tegetpoint.c -o /work/baseline-$arch.s 2>/work/error-$arch; then
      echo "FAIL: baseline unexpectedly accepts Point result ($arch)" >&2
      exit 1
    fi
    grep -q "incompatible types" /work/error-$arch
    "$cc" -Werror -O2 -I/work/out-current/CIncludes -S \
      tests/tegetpoint.c -o /work/current-$arch.s
    "$cc" -Werror -O0 -I/work/out-current/CIncludes -c \
      tests/tegetpoint.c -o /work/current-$arch-O0.o
    echo "PASS: $arch rejects baseline Point API and compiles corrected API at O0/O2"
  done
  grep -Eiq "\\.short[[:space:]]+0x3f3c, 0x0008, 0xa83d" /work/current-m68k.s
  grep -Eq "bl[[:space:]]+\\.TEGetPoint" /work/current-powerpc.s
  echo "PASS: 68K trap sequence retained; PPC calls native TEGetPoint"
  echo "Compile checks only; runtime ABI behavior remains unmeasured."
'
