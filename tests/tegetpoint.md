# TEGetPoint return validation

This change uses publicly documented API facts, not copied SDK declarations or
comments. The implementation participant inherited an earlier proprietary-header
audit summary; this is not a claim of formally separated clean-room authorship.
No Apple SDK files were fetched or read for this patch. AI assistance was used.

## Public source ledger

Retrieved 2026-12-27:

- *Inside Macintosh: Text*, TextEdit, p. 2-108:
  https://dev.os9.ca/techpubs/mac/pdf/Text/TextEdit.pdf#page=104
  The result is a Point; empty text is valid, and a shared line boundary uses
  the next line's start. These facts motivate the public type and guest cases.
- *Inside Macintosh: PowerPC System Software*, Introduction, pp. 1-43, 1-48:
  https://developer.apple.com/library/archive/documentation/mac/pdf/PPC_System_Software/Intro_to_PowerPC.pdf#page=46
  Composite results use caller-provided storage in GPR3; ordinary arguments then
  begin in GPR4. Equal byte sizes do not imply equal result conventions.

The existing MIT definitions supply the dispatcher and selector. Executor's
internal packed result is deliberately retained; this patch only changes the
Toolbox-facing definition. No generator-wide change is needed.

## Checks

Baseline: Multiversal `0b3806c82e2b5a7347c99f7fdf35de890e285ac4`.
Compiler: `ghcr.io/autc04/retro68@sha256:e8b6cc8ac3c0cf26dcb299d5396cc7055c102b6bc46b67e2df960453af8ae92b`.

```
ruby tests/tegetpoint_return.rb
sh tests/tegetpoint_compile.sh
ruby make-multiverse.rb -G CIncludes -o /tmp/point-c
ruby make-multiverse.rb -G Executor -o /tmp/point-executor
```

Generate the baseline in separate directories and compare all files. Observed:
Executor output byte-identical; CIncludes output differs only in the public
TEGetPoint result type. Rez, 68K library assembly and generated glue unchanged.

The compile script archives the exact baseline above, generates baseline and
current headers in disposable directories, and uses the pinned Docker image to
compile `tests/tegetpoint.c` with both compilers, `-Werror -O2 -S` and
`-Werror -O0 -c`, with explicit
include paths. It requires the documented Point API to fail compilation against
baseline headers on both targets and pass against corrected headers. It also
checks the emitted 68K trap sequence and the native PPC call. This negative
check demonstrates a baseline public-type mismatch, not a 68K runtime failure.

A separate manual comparison of the baseline's LONGINT-returning wrapper with
the corrected Point-returning wrapper produced identical 68K assembly apart
from source filename. That comparison assesses preservation of the old scalar
calling sequence; it is distinct from the negative Point API compile test.

These are generation and compile checks, not runtime proof. Guest execution,
full Retro68 rebuild and Executor compilation/execution remain unmeasured.
Before upstream submission, test empty, wrapped and edited text at multiple
offsets on owned disposable 68K and PPC guests without local overrides; record
coordinates, guest settings, source/compiler digests and recovery. Keep media
and captures outside Git.
