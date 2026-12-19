# Note 3385 - Floor scatter effects

## Recovery

Replaced the zero-return placeholder in `conker/src/game/generated_1B81D0.c`. The emitter samples the floor below a randomized position. Each successful sample produces a primary spawn attempt and one to four smaller secondary attempts. Successful allocations receive the sampled height at +0x170. The sixth argument is unused.

Both retail callers ignore the result. The complete 68-byte wrapper `func_1518B264` still matches. The call at 0x15029904 in `func_150265CC` is verified in retail only. Its production body remains a separate 3,451-word placeholder.

## Verification

IDO -O2 -g3 emitted the complete 257-instruction body. The 258-word ROM slot [0x1B8758, 0x1B8B60) includes one alignment word. Ten checked rows bind the five float constants to the retail base 0x800A73E0 without changing instruction words. All 20 constant bytes match ROM at 0x24BEA0.

Isolated and production Make reproduced the predicted ELF `fb53ff7b24143033ddf0ef30669376275b73647862d9ef671a4c2eea415a25e1`. Three symbol entries changed order. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were preserved.

Tools commit `9aff3ecb` checks the slot, wrapper and guest behavior. All 1,025 cases passed in the guest and in native 32-bit builds at -O0 and -O2. Guest coverage reached all 257 instructions. Cases include null origins, nonpositive counts, missed floor samples and failed allocations. Random, trigonometric, floor and spawn helpers were modeled. Gameplay and hardware remain untested.

Total 5,339 / 5,515 (96.81%). Game 4,666 / 4,842 (96.37%). All 176 remaining differences are in Game.
