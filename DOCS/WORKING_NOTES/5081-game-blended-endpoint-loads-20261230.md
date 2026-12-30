# Game blended endpoint loads

[advanceBlendedEndpoints](../../conker/src/game/generated_1BA1D0.c#L1251)
is `func_1518EF54`. A comma expression sequences the updated X coordinate
read before the X blend. IDO now emits the retail load order at words
39 and 40. The Y and Z reads, two timestep bindings and arithmetic
grouping from [Note 4831](4831-game-blended-endpoints-20261229.md)
remain unchanged.

The compiler matches 62 of 65 words directly. The three remaining guards
reverse the inputs to the final single-precision additions at words 51,
57 and 61. The [verifier](../../scripts/verify-blended-endpoints.py)
now rejects other offsets and checks that each substitution exchanges
only the two source registers of an add.s instruction.

## Checks

- The motion model passed 7,568 guest cases per stream covering all
  65 words, plus 1,584 cases per stream across all 88 aligned overlaps.
  Raw NaNs are compared by classification. No payload differences appeared.
- The caller test passed 288 cases through the 16-word dispatch window.
  The 185 fault-prefix comparisons cover fitted and retail code.
- SDK32 passed 4,096 direct and 4,096 typed callback cases per profile
  at -O0, -O2 and -O3 under UBSan, with 16 negative controls. Hardware
  floating-point flags and live gameplay remain untested.
- All three compiler profiles preserved the other 60 functions. The padded
  object and private ELF matched baseline. Focused Make retained all
  1,475 object hashes, ELF, map, binary and progress CSV. All 5,919
  converted functions match retail. The complete US ROM retained SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
- The sibling PC port has separate generated code. No port or Release edits.
