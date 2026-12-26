# Ring point particle

## Game

`func_150C99B4` (`emitRingPointParticle`) builds and submits a kind 0x26 particle for one ring perimeter point. [Note 2680](2680-game-ring-emission-callback-byte-match-20261124.md) documented a single multiply operand swap at +0x1DC.

Keeping the last random draw in the speed expression and dropping the separate base local on IDO restores the 168-byte frame and retail multiply order. IDO loads growthRate after that draw. The host branch performs the draw and subsequent read in separate statements because C does not specify the evaluation order of the multiply operands.

## Verification

- All 138 words and 18 relocation sites match directly. The other 18 compact functions kept their instructions and relative relocations. The entire padded object is unchanged.
- The [regression](../../scripts/verify-ring-point-particle.py) compares the linked callback, caller window and dispatch pointer to the US ROM. The guest oracle passed 780 cases plus 48 dispatch cases starting at 0x150C8CB8 with staged registers. The RNG, direction and submission services are modeled.
- The existing native fixture generator ran against the current C source. Each of -O0, -O2 and -O3 passed 512 cases. A negative control that read the growth rate before the final draw failed as expected.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress rows. The duplicate recipe warnings remain. All 5,919 linked C functions match with zero drift. The assembly audit retains 132 slots. The independently reproduced 67,108,864-byte US ROM matches SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,276 guarded functions use 92,650 rows. Game has 1,209, Init has 61 and Debugger has six.
