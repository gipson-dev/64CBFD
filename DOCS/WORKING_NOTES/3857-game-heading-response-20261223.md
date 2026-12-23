# Heading response - 2026-12-23

func_15052760 subtracts the current movement heading from the saved heading, wraps the difference to a signed halfword, and scales it by 100 / D_800CC264 using integer arithmetic. The scale denominator must be nonzero. The retail code divides before testing ID 8 or bit 3 of the actor flags at +0x22C. It explicitly accepts ID 0x29 before excluding ID 8.

The ordinary response blends by 0.08 with divisor 7, or 40 for ID 10. When byte +0x226 is 0xFF, the new sample comes from bits 8 through 15 of the scaled difference. A change in its sign bit suppresses this update's target value. This path stores the sample even for zero weight, uses divisor 4 and blends by 0.3. A zero weight at +0x1E5 leaves the floating-point field at +0xC4 unchanged.

## Call sites and compiler comparison

func_150528C8 calls at 0x15052E7C and saves the actor in the delay slot. func_150B1484 calls at 0x150B17A4 and loads the signed previous heading in the delay slot. Neither consumes a return value. The latter's declaration in generated_DE5A0.c now agrees with the void definition. No aligned target address literal was found in the decompressed image.

The unsigned cast before subtraction and the sample store after the blend and divisor assignments reproduced all 90 instructions and six bindings without guards. The private padded objects for both files matched their baselines.

## Verification

Retail, raw relocated and padded MIPS each passed 10,800 cases at the two original call sites with controlled inputs and full 812-byte actor comparisons. Native 32-bit tests passed 43,008 cases at each of -O0 and -O2 across all 256 IDs. They caught mutations to the divisor, sign mask, sample shift and flag mask. These tests used nonzero scale denominators. No gameplay or host-port test was run.

Production Make rebuilt both files, including the separate func_1504CB98 compiler profile, with unrelated dependency timestamps suppressed. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,782 word guards, unchanged. All 5,804 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 247 assembly functions occupy 208,636 bytes, including 110 frames for further caller and ABI review.
