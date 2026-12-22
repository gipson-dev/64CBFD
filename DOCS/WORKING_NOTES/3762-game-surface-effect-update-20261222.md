# Surface effect update - 2026-12-22

func_150FD514 completes generated_129EE0.c. IDO produces all 382 words directly from C with a 128-byte frame and 53 relocation bindings. The guard CSV is unchanged. The earlier creator selects mode 43. In func_1513CFE4, the load from D_80089D60[43] selects 0x150FD514 via 0x80089E0C and the indirect call at 0x1513D090. A zero return sets the removal flag.

The effect follows the actor in X and Z. Its width grows, holds and shrinks as the remaining time passes 20 and 10. Emissions consume credit only while it exceeds one. The burst runs once at or below ten, with extra effects on a ground hit. The decal follows the horizontal position and keeps its height. The callback preserves both sound handles, so it does not initialize the second handle identified in Note 3761.

## Stale links

A missing actor retains the previous horizontal position. An inactive or recycled actor takes a different retail path. It clears the pointer, then reads through it at offsets 0x14 and 0x1C. The IDO path preserves those instructions. The host C branch retains the previous position on a stale link and explicitly sequences the random draws. Sentinel values in mapped low memory establish the MIPS read addresses only. Actual console behavior has not been tested.

## Verification

The MIPS suite passed 4,096 calls through the dispatcher with linked sine and angle helpers. It controlled RNG, sound and effect endpoints. The native 32-bit harness passed 65,536 two-update cases at each of -O0 and -O2, including stale links and burst suppression. All 16 mutation runs trapped. The creator and distance dispatcher regressions passed again. Tools commit cba88cfb adds the retail slot, callback table and detachment tests in tests/test_game_surface_effect.py. The surface and arc suites passed all five tests.

The frozen 541-slot inventory now has 341 assembly entries covering 265,360 bytes with 202 frame candidates. Scoped Make ignored unchanged Makefile and CSV timestamps. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,710 converted functions matched with zero address drift. Of these, 4,003 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
