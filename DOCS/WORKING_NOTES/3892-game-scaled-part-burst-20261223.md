# Scaled parts and directional particles

func_15138C80 calls func_15139768 at 0x15138DE8 with scale 0.6 for type 15 and at 0x15138E08 with scale 1 for type 2. The actor, impact point, scale, ground, byte slot and context agree with the recovered signature. The aligned ROM scan found no pointer reference.

One draw selects a mask from 8, 12, 10 and 0. Set bits select attached parts 97 through 100. Each successful allocation gets tag 12 at offset 0x170. A missing transform or low nibble 15 stops processing after the attachment pass. Otherwise five to eight directional particles precede the detached parts 93 through 96 selected by the complementary bits. Both part records use half the sum of the actor extents multiplied by the caller's scale.

The eleven arguments to func_151C5F44 include the float mode 0x3F736BE3 documented in [Note 3075](3075-game-directional-particle-constructor-match-20261215.md). Each particle consumes seven random draws. The non-IDO path explicitly preserves their order.

The compiler produces 387 words with a 464-byte frame and 48 relocations. Loading the spin minimum from D_800A490C reduced the candidate from four guards to two. The remaining pair binds the ROM-checked range at D_800A4910. No scheduling or register corrections were needed. The existing compact load expectation for func_1513A5E0 advances by four bytes. Both corrupted word and relocation controls failed as intended.

In 256 MIPS cases the real dispatcher selected both scales across all four masks. The harness covered failed allocations, both early exits and burst counts 5 through 8. Actor queries, ground setup, RNG, transforms, constructors and copies were controlled. Retail, raw and padded traces agreed across 68,585 words. Native 32-bit -O0 and -O2 matched and detected removal of the scale and a changed pitch modulus. Visible gameplay remains untested.

All 1,475 production objects, ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only this routine changed language in progress data. All 5,836 converted functions match without address drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The audit accounts for all 541 original slots. The 215 remaining assembly functions occupy 175,336 bytes with 76 frames for review.
