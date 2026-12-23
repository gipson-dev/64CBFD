# Fading burst factory - 2026-12-23

func_151541B8 completes the C conversion of generated_17CAF0.c. All 41 functions in this object now have C definitions. Existing guards for other functions remain in place.

The factory rejects nonpositive lifetimes before drawing random values. With a nonzero height it samples only the second rotation and the second motion component. Zero height samples all three rotations and the two outer motion components. The model uses resource 0x54 and lifetime selector 15. A successful allocation receives the 24-byte FadingBurst payload at +0x170 for func_1515452C. Its fade coefficient is the initial opacity divided by lifetime squared.

## Callers and compiler evidence

The 13 retail calls are at 0x150D641C, 0x150DF168, 0x150E0B6C, 0x150EBA00, 0x150EBE58, 0x150F1EE0, 0x150F8004, 0x150FCCE0, 0x1510414C, 0x151A6E9C, 0x151C058C, 0x151C9A00 and 0x151D56FC. No aligned pointer literal was found in the decompressed image. Caller declarations vary in their pointer types but agree on four float arguments, a byte slot and a word context.

Testing height directly and keeping a separate integer flag after the payload restored the 0xC0 frame and branch scheduling. IDO produces all 221 words with 20 relocations. The raw relocated body equals retail and the full padded object equals the baseline.

## Verification

Each of retail, relocated raw and padded code passed 2,496 MIPS cases starting at the 13 call instructions with seeded arguments and their actual delay slots. Checks covered the complete descriptor, random draw sequence, the four lifetime cases, both signs of zero height, positive and negative heights, unsigned opacity conversion, failed allocation and the retail memcpy destination and boundaries. Native 32-bit builds at -O0 and -O2 passed 6,144 cases each and detected mutations to the fade denominator and selector. The tests intercepted allocation and used controlled random values. They do not cover full callers or rendering.

The production build compiled generated_17CAF0.c directly with IDO and ran the object padder. The first verification script expected an assembly processor invocation. The revised check verified its absence and the direct compile command in the original production log against the same frozen baseline. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,782 word guards, unchanged. All 5,814 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 237 assembly functions occupy 201,736 bytes, including 98 frames for further caller and ABI review.
