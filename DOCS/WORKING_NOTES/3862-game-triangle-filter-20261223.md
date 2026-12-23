# Cell triangle filtering and height bounds - 2026-12-23

The recursive cell builder func_15001DE0 calls func_15002248 at 0x15001E60. This was the only direct Game call and no aligned pointer to the function was found in the decompressed image. The caller now keeps the filtered list as a u16 pointer and passes the address of that pointer as the eighth argument. The recursive interface retains the 32-bit guest address.

The allocation reserves a halfword for the count plus one for every input index. The filter copies accepted indices in input order, returns their count and stores it in the leading halfword. The empty case still allocates a list and clears both bounds. A zero result from the box test accepts the triangle. The X and Z midpoint shifts round negative odd sums down. The encoder in [Note 3861](3861-game-triangle-encoder-20261223.md) uses signed division toward zero instead.

D_800DBE44 supplies signed height pairs. With a step of 1 shifted left by D_80082FA0 + 1, the two formulas are `(minY - (step - 1)) & -step` and `((maxY + (step - 1)) & -step) + (step - 1)`. The first accepted pair seeds both outputs. Later pairs expand the range.

## Verification

Ordinary IDO compilation matched 198 words, a 0xC8 frame and nine relocations. The padded owner matched in full. Retail, relocated raw and padded code each passed 1,950 MIPS probes split between direct entry and a bounded caller window. The actual box test ran with a controlled allocator. Cases included empty input, all 64 acceptance masks over six indices, absent corners, signed height extremes and five shifts. Checks covered allocation arguments, all nine coordinates, output order, bounds, count, output sentinels and input preservation.

Native 32-bit probes at -O0 and -O2 passed 2,240 cases each with a controlled predicate. Each rejected changes to upper rounding and predicate polarity. These probes make no gameplay or allocator-exhaustion claim.

The scoped production build recompiled game_2DF70.c. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,782 word guards, unchanged. All 5,807 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 244 assembly functions occupy 206,700 bytes, including 106 frames for further caller and ABI review.
