# Angular effects and trail dispatch - 2026-12-23

func_151ABE40 draws the color before checking the descriptor. The selected five-byte row supplies two signed preset indices at offsets 0 and 2. Each nonnegative retail index triggers one unsigned random draw modulo the inclusive range and one call to func_1514C678 with selector 11 or 12. The sentinel is exactly -1. Each callback receives the descriptor, context and color. The final byte selects a trail if descriptor bit 0 at +0x1C is set. Retail kind 4 skips both angular calls but still allows the trail.

## Match and callers

The first C version emitted 141 words. Declaring each preset pointer in an inner scope after building its callback context recovered all 142 words and 14 relocations with the ordinary IDO profile. No new guards or padding were required. The full generated_1D92F0 object matched after padding.

The decompressed Game scan found twelve direct calls and no aligned pointer to the function. The nine sites in generated_1D6E80 use kinds 3, 3, 1, 1, 2, 2, 4, 4 and 3. The sites in generated_1D92F0, generated_1ED0F0 and generated_1F4650 use 5, 2 and 2. The fifth argument is stored in the call delay slot.

## Verification

The retail, relocated raw and padded bodies each passed 468 MIPS cases including bounded windows at all twelve calls. Registers were seeded at the windows and helper calls intercepted to check draw order, counts, position, callback context, channel, trail and saved registers. Native 32-bit probes at -O0 and -O2 each passed 4,096 synthetic cases across all enable masks and descriptor flag bytes. Both caught an incorrect trail intensity and an incorrect angular selector. These probes cover dispatch, not visual effects in gameplay.

The scoped production build compiled the owner once with the generated-object padder. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,782 word guards, unchanged. All 5,805 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 246 assembly functions occupy 208,068 bytes, including 108 frames for further caller and ABI review.
