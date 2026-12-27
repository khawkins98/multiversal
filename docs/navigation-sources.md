# Navigation dialog options sources

This change was prepared with AI assistance from the existing MIT definitions
and public Apple documentation, accessed 27 December 2026. No SDK headers or
local application compatibility declarations were consulted. This is a source
record, not a certification of legal status.

Before editing `defs/Navigation.yaml`, the following contracts were checked:

- Apple's [Navigation Services Reference](https://leopard-adc.pepas.com/documentation/Carbon/Reference/Navigation_Services_Ref/index.html),
  Data Types / NavDialogOptions: the existing fields end in popupExtension,
  followed by 494 reserved bytes. The field order is unchanged. With the
  generator's two-byte packing and 32-bit pointers, reserved starts at 1554
  and the completed record occupies 2048 bytes. These offsets are calculated,
  rather than separately asserted by Apple.
- The same reference, Dialog Configuration Options: the values added here
  cover disabling translation and the type menu, previews and multiple files.
- Apple's [deprecated function reference](https://leopard-adc.pepas.com/documentation/Carbon/Reference/Navigation_Services_Ref/DeprecationAppendix/AppendixADeprecatedAPI.html),
  NavGetDefaultDialogOptions: returns OSErr and accepts one mutable
  NavDialogOptions pointer. The availability note specifies CarbonLib 1.0 or later with
  Navigation Services 1.0 or later; the Mac OS 9 guide supplies the classic use
  evidence.
- Apple's [Programming With Navigation Services in Mac OS 9](https://leopard-adc.pepas.com/documentation/Carbon/Conceptual/NavServicesConcepts/NavServicesConcepts.pdf),
  Navigation Services Tasks / Opening Files and Saving Files: initializes the
  classic options through this function before using the classic dialog calls.

The source reference is Carbon-era, but retains the older NavDialogOptions
record separately from NavDialogCreationOptions. No Carbon-only fields or
version changes are introduced. The existing version constant of zero is
retained, not independently reverified by these documents. The existing NavigationLib binding mechanism
is used for the initializer, consistently with the adjacent functions.

## Boundary

The public reference describes a version-2 NavReplyRecord. It does not establish
what reserved storage the existing classic version-0 record requires. That
record is deliberately unchanged pending an independent classic source or
runtime experiment. This patch therefore does not certify that open/save calls
are safe with the existing reply record. It completes options initialization
only. Callback signatures and callback records likewise remain separate work.

## Checks

From the repository root, generate each consumer in a separate output directory:

```
ruby make-multiverse.rb -G CIncludes -o /tmp/navigation-c
ruby make-multiverse.rb -G Executor -o /tmp/navigation-executor
```

The CIncludes generator also builds the 68K wrappers and needs the Retro68
compiler tools in PATH. For each of `m68k` and `powerpc`, compile the fixture:

```
m68k-apple-macos-gcc -x c -I /tmp/navigation-c/CIncludes -c tests/navigation_options.c -o /tmp/navigation-c.o
powerpc-apple-macos-gcc -x c -I /tmp/navigation-c/CIncludes -c tests/navigation_options.c -o /tmp/navigation-ppc.o
```

Repeat with `-x c++`. On the tested base revision, strict 68K C++ encounters
existing FSRead/FSWrite void-pointer conversions; `-fpermissive` permits that
check. The PowerPC C++ check passes without that workaround. The fixture tests
calculated layout, constants and an actual initializer call. Its optional
`navigation_options_probe` function is for a guest harness; compilation does
not establish that the guest probe passed.

Compared with upstream 0b3806c, Executor output changes only api/Navigation.h
and structdump/Navigation.cpp: the added declarations, reserved storage and its
field logger. No trap table or calling convention output changes. Executor
itself has not been built or run.
