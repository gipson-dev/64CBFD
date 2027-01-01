# Grouped vertex colour blend

[blendGroupedVertexColours](../../conker/src/game/generated_1A0E60.c#L25)
(func_151739B0) now uses the running RGB offset for all three channel
reads. The offset starts at zero and advances by three for every element.
The mode-zero bank uses subtraction of the negative byte displacement
to retain IDO operand order. The unsigned 16-bit index promotes to int,
so the displacement is between 0 and 196,605. Green and blue each
keep their base read on the line with the vertex write for scheduling.
Alpha remains untouched.

The combined change matches 112 of 172 words directly in the original
64-byte frame. Ten guard sites were removed and four retained sites
needed new expected values. No new sites were added. Both wrapper
functions kept their original bytes and bindings. The final wrapper
has 27 instructions followed by a separate zero alignment word.

## Verification

- Run [the slot verifier](../../scripts/verify-vertex-colour-blend.py)
  and [the native name check](../../scripts/verify-native-function-names.py)
  under WSL. The latter compiles the actual owner with the new alias.
- The private replay adapted Note 2862's models to the current ROM,
  raw owner, private fitted owner and production object. The historical
  guest report hardcodes 70 guards. The fresh comparison of raw and
  fitted words and bindings establishes the current count of 60.
- The guest suite ran 1,536 cases per stream. Both complete wrappers
  ran 432 cases in total per stream with a bounded lookup helper.
  The native suite passed 674 cases at each of -O0, -O2, -O3 and
  separate translation unit LTO. Six source mutations were detected.
  These checks cover modeled behavior. They do not establish raw fault
  ordering, a return value for this void function or live gameplay.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5408-private.
