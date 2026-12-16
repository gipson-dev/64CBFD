# 3131. Timed quad emitter

December 16, 2026

[The recovered C function](../../conker/src/game/generated_112F90.c) replaces the zero-return stub at `func_150E5AE0`. All 316 words match [the retail listing](../../conker/asm/112F90.s) and the original ROM from `0x112F90` through `0x11347F`. The slot contains 313 instructions and three alignment words.

## Behavior

- The active state must equal 1. The timer advances by the frame step. Above 130 it resets to the negated remainder of a random draw modulo 30.
- Above 30 the intensity rises by twice the step while below its cap. It can overshoot the cap. At or below 30 the intensity falls by the step. Reaching zero disables the effect, but the current invocation still calls `func_150E4514` and evaluates the final emission chance.
- A full group of ten emits unconditionally. A partial group draws modulo 11 and compares the result with the remaining intensity plus one. The short circuit preserves the RNG sequence.
- The emitter draws two angles around the configured center and two heights. Angles less than five degrees apart raise both ends by 150 units. One angle then flips by 180 degrees. Sine and cosine place the endpoints 3,000 units from the view origin in the horizontal plane.
- The [quad factory](../../conker/src/game/generated_10EF60.c) receives 28 arguments including lifetime 15 and texture index `0x43`. The [sole direct caller](../../conker/src/game/generated_117490.c) at `0x150EA8EC` passes no arguments and ignores the return value. Correcting its declaration to `void func_150E5AE0(void)` preserved all 11 functions and the complete caller object.

## Matching evidence

The standard IDO profile emits 310 of 313 body words directly, with a 208-byte frame and 43 relocation sites. Three expected-word guards change only the register holding the five-degree tolerance from `$f30` to `$f22` at offsets `0x254`, `0x2A0` and `0x2B4`. Both registers are saved. The load and both comparisons form a single lifetime with no intervening calls. Later uses redefine each register first. The prior guard rows and Makefile are unchanged.

- Five placements gave identical results across ten independent GNU links. Six corrupted guard checks and twelve instruction mutations were rejected.
- The [regression tests](../../tools/tests/test_game_timed_quad_emitter.py) compare 264 cases each for retail and unguarded compiled MIPS, then the same cases in 32-bit native C at `-O0` and `-O2` with undefined-behavior checks. They verify timer and intensity writes, RNG and helper order, both flips and all factory arguments. The tests assume a positive angular range when emitting and the RNG's nonnegative 30-bit output. The helpers are controlled. Visual behavior remains unverified.
- Both isolated and installed suites passed 242 tests. The shared tooling audit rechecked 11,401 prior files. All 1,454 other objects, 5,947 other named functions and 189,088 protected data bytes across 720 owners remained unchanged.
- A first assembly reference introduced three address constants and an object-name symbol through the macro include. Using the original instructions inside the standard object header removed those extra symbols. The corrected reference, independent prediction, private Make and ordinary production Make agree across the entire ELF. The size stayed fixed. Of the 1,214 changed bytes, 888 are code and 326 are symbol and string metadata.
- Production ELF SHA-256 is `b6c449f8acb2eeeead1b18841ff52ab7b98ce176840b5db41ab0427a1daa326a`. Private evidence archive SHA-256 is `b15949e1ed3840b1fe7f4ed099d0fd886458cebbb91de1d72be1aa2d855375b9`.

## Checkpoint

**5,095 / 5,527 (92.18%)** total and **4,422 / 4,854 (91.10%)** Game. Init remains 492/492 and Debugger 181/181. Zero address drift. Another 156 matches reach 5,251.

Next inspect the 255-word `func_150E63A0` in [generated_113480.c](../../conker/src/game/generated_113480.c). [The dispatcher](../../conker/src/game_169510.c) calls it indirectly at `0x1513DC24` through slot 15 of `D_80089E1C`. The word at `0x80089E58` agrees with the ROM and the caller expects `Vtx *(u8 *, s16)`. Verify the null return, the two 64-byte copies on first use and the zero-length cross product. This callback remains uncredited.

The sampled PC-port drawroot output has an empty stub for this function. Active host build provenance remains unconfirmed. No changes were made to the host project, frozen Release, saves or separate tools checkout.
