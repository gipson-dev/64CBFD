# 3185. Owner trail particle emitter in slot 56

December 17, 2026 · Game · `func_150D54C8` · `conker/src/game/generated_1028F0.c`

## Lifetime and emission

The preceding factory `func_150D5440` stores an owner pointer, the owner's identity byte and a zero accumulator in a 12-byte payload at record offset `0x28`. The dispatcher `func_15149264` calls the handler at `0x151492B0` through `D_8008A4E8[56]` (VA `0x8008A5C8`, ROM `0x22F088`). It passes the record and ignores the return register. No direct caller was found.

An inactive owner or an identity mismatch sets the record lifetime to −1. The callback otherwise requires the float at owner offset `0x28` to be below 8 and the low five bits at `0x184` to equal 14. The exact game meaning of those fields remains open. The callback accumulates the frame step times a random rate and only emits while the accumulator exceeds one.

The callback looks up owner motion once per batch, falling back to the vector at `D_800A5480`. The orientation helper takes yaw in radians and unit scale. Each emission selects a side, offsets the origin by 35 along the perpendicular and samples a longitudinal span of 180. The vertical position comes from owner offset `0x180`. Horizontal acceleration accounts for owner motion. The remaining draws select lifetime, alpha, square size, a float at descriptor offset `0x54` and two render flags. Each call to `func_15130280` consumes one unit regardless of its return value.

## Compiler and image checks

The original placeholder differed in 284 of 297 words. Restoring the byte narrowing after the random draw, the separate byte at descriptor offset `0x66`, and the original floating-point operand order restored all 13 call positions and the 272-byte frame. The compiler emits 278 words in place. The 19 guards only exchange the owner and payload registers `s1` and `s2`. A mechanical permutation of the compiler's register fields reproduces the entire retail body. No word was inserted or omitted. All 37 relocations were checked separately. The Makefile binds ten floats to `D_800A0A3C`.

Both padding paths agreed. Fifteen independent links across five placements passed. Every guarded offset rejected both a stale instruction and a stale relocation. The other 16 functions in the mixed C and assembly owner stayed fixed before and after padding. All 17 slots now match across the 7,392-byte owner.

- The raw and retail streams each passed 451 guest cases. Both reached 296 words. Word 26 duplicates the height load in the taken branch's delay slot. The alternate path exits before reaching that duplicate.
- Another 384 cases exercised the original dispatcher, including owner expiry, revival and release. In 768 cases the original integer and floating-point random generators ran against a separate seed model. Motion lookup, orientation and particle creation used controlled stand-ins.
- All 951 paired memory interruptions agreed on public memory, calls, observations and floating-point status. The first model computed the vertical acceleration last. Matching the original component order restored the intermediate status comparison.
- The native 32-bit harness passed 126 cases each at `-O0`, `-O2` and `-O3`. The tests detected 22 instruction mutations and ten source mutations. Removing an unused local left the padded object and the complete ELF unchanged. Both isolated and installed suites passed 432 tests. The tools audit rechecked 11,463 unchanged helpers and fixtures.

Production Make rebuilt one owner. The full ELF agreed with the isolated build, independent prediction and original assembly substitution link. Of 948 changed bytes, 926 belong to the target. The remaining 22 comprise ten symbol-table bytes and twelve string-table bytes from the size change and two pairs of reordered names. All other 1,454 objects stayed byte-identical. The protected data audit covered 189,088 bytes in 720 owners. A follow-up dry run requested no compilations.

| Evidence | SHA-256 |
| --- | --- |
| Production ELF | `f25268a014eee6d90b9398001cddefd49beaffcf4a7e05595f312dae80b2619a` |
| Private qualification archive | `fe247b89d7be2da543e6b7346033aca7ff54f0ef8e923b5bbb59ee2659c343b4` |

The sampled PC-port source still contains an empty callback. Active host build provenance is unverified. The separate tools checkout, host source, frozen Release and saves remain unchanged. Gameplay and hardware acceptance remain outside these checks.

## Progress

**5,149 / 5,527 (93.16%)** overall and **4,476 / 4,854 (92.21%)** in Game. Init and Debugger remain exact. The remaining 378 differences are all in Game, with zero address drift. Another 102 matches reach the 5,251 needed for 95%.

Next, qualify `func_151B1B34` in slot 21. Its 286-word slot differs in 271 positions. All 15 direct calls resolve to byte-exact providers. It receives no matching credit here.
