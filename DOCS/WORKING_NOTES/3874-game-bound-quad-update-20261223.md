# Bound quad update - 2026-12-23

func_151BE210 refreshes two axis targets and an opacity target on independent timers. The comparison is strictly below zero after subtracting the time step. The second axis chooses between two ranges. Width and height ease toward their targets every update. The existing BoundQuad1E73B0 view now names the timer and target fields while preserving the offsets used by func_151BE4B8.

## Dispatch and compiler evidence

The only aligned address literal in the decompressed image is at 0x22E8B4, mapping to 0x80089DF4. This is index 37 of D_80089D60. The call through actor byte +0x71 is at 0x1513D090 inside func_1513CFE4. There are no direct Game calls.

All 170 words match after resolving 22 relocations. The dimension coefficient must retain the binary32 value 0x3F266667. The shorter decimal 0.65f rounds to a different value. The Makefile binds the +4 literal via D_800AA8A0 to D_800AA8A4. The existing impact scale at pool offset zero retains its two explicit relocations to D_800AA7F4. Replacing that independent scale with a direct load changed the scheduling of func_151BB61C, so those guards remain.

## Verification

The retail, raw relocated and padded versions each passed 1,536 MIPS cases from 0x1513D070 to 0x1513D0A8 using controlled random draws. They checked all 376 actor bytes, timer combinations including equality, both range choices, the random call trace, opacity conversion and the return value. Native 32-bit builds at -O0 and -O2 each passed 2,048 cases and rejected a changed timer comparison and the rounded coefficient. These tests do not cover the rendered appearance.

The predicted and production objects agree. All 57 function layouts are intact. The only text byte difference is the +4 addend and the two associated relocation records use D_800AA8A0. The separate undefined symbol D_800AA8A4 is no longer needed in this object. All other 1,474 objects retained their hashes. The complete ELF change is reproducible by exchanging the values and names of absolute symbols D_800A011C and D_800AA8A4 at indices 6557 and 6558. This accounts for all 12 differing bytes. The decompressed binary is unchanged. All 189,088 protected bytes passed. Only the target's language changed in the progress data. The 93,782 existing guard rows are unchanged. All 5,818 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 233 assembly functions occupy 198,416 bytes, including 94 frames for further caller and ABI review.
