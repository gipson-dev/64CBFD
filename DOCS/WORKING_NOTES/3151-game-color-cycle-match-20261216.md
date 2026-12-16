# 3151. Color cycle

On 2026-12-16, `func_150D2450` replaced the zero-return placeholder in `conker/src/game/generated_FF900.c`. The entire 672-byte slot matches at `0x150D2450`. The production recount reached **5,115 / 5,527 (92.55%)** overall and **4,442 / 4,854 (91.51%)** in Game. All 412 remaining differences are in Game, with zero address drift. Another **136** matches reach the 95% threshold of 5,251.

## Callback and color calculation

The dispatcher `func_15149264` uses the signed byte at record offset `0x11` to select a callback. It skips the call for -1. Entry 45 of `D_8008A4E8` holds the address of this routine at `0x8008A59C` (ROM `0x22F05C`). The indirect call is at `0x151492B0`. All 392 table bytes and all 45 dispatcher words match.

Starting at record offset `0x28`, the routine reads four groups of three floats. Each channel uses its base plus its scale times the sine of its phase. The routine converts the results to unsigned bytes and passes them to `func_1515D4D4` with priority zero. It then advances each phase by speed times `D_800BE9A4`, wrapping the result through `func_15144B68`.

Keeping the sine calls in the three argument expressions gave the original spill locations and load order under IDO. C leaves argument evaluation order unspecified. The native tests accept any order for the three independent sine calls and require all three before the color submission.

## Verification

- All 165 instructions and three alignment words match under the standard build. The stack frame is 48 bytes. No Makefile or word patch changes were needed.
- The raw object, padded object and independent assembly reference agreed at five placements across 15 links. All 13 relocation sites match, including seven calls to three existing helpers.
- Each object passed 64 direct guest cases and eight dispatcher cases. The guest tests execute the original angle wrapper, simulate sine and color submission, and check the floating-point control register around unsigned conversion. The native C tests cover 20 in-range cases each at `-O0` and `-O2`. Out-of-range conversion behavior was checked only in the guest. The tests detected all 25 instruction mutations.
- Both isolated and installed suites passed 335 tests. The tools comparison fingerprinted 11,417 prior files. Both builds matched the independent link and complete predicted ELF. Of 451 changed bytes, 449 were code and 2 were symbol size metadata. The other 1,454 objects and all 189,088 protected data bytes stayed fixed.
- The sampled PC-port scene contains an empty definition for the callback. Its use in the active port build remains unverified. No gameplay test was run. The port, Release files and saves were untouched.

The production ELF SHA-256 is `e8b5eb7a77fa1ef522b710d239e7e7c8b38d60a4c2ef11d7c5cb7e2e6e2058e3`. The private archive SHA-256 is `90d54af7c4e9421a59f1ef630780de7903d13b7e5ed07bae894d35b1f44348ee`.

## Next

Verify the velocity, position and rotation updates in `func_1518A5F4`, then compare the other two functions in `generated_1B7870.c`. This next candidate has no matching credit in the totals above.
