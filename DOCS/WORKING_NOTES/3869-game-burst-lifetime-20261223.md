# Burst lifetime callback - 2026-12-23

func_1515452C updates the first size component and, when flag bit zero is clear, the second. It sets the opacity byte from the quadratic fade at the current age, then advances the age. Only an age strictly above the limit returns zero. A surviving actor advances on all three axes.

## Callback and compiler evidence

No direct Game call was found. The only aligned pointer in the decompressed image is at file offset 0x22E3AC, corresponding to 0x800898EC. This is index 15 of D_800898B0. The dispatcher func_151321D0 reads actor byte +0x71 and calls through this table at 0x15132264. The adjacent factory func_151541B8 stores selector 15 at stack offset 0xA1.

Keeping the size temporary inside its own scope reproduces the frame-free 86 words and both relocations under IDO. No new guards were needed. Native arithmetic assumes a nonnegative square root input and a fade result convertible to an unsigned word.

## Verification

Retail, relocated raw C and padded code each passed 1,152 MIPS cases from the start of func_151321D0 to the join at 0x15132278. The test compared all 400 actor bytes and the dispatcher expiry decision across eight ages, four flags, four time steps, three lifetime margins and three fade inputs including an unsigned high-bit value. Later dispatcher logic and rendering were outside the test.

Each native 32-bit build at -O0 and -O2 passed 384 cases and rejected mutations to the lifetime comparison and flag mask.

The production build recompiled generated_17CAF0. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,782 word guards, unchanged. All 5,813 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 238 assembly functions occupy 202,620 bytes, including 99 frames for further caller and ABI review.
