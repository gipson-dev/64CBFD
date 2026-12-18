# 3214 - Stage transition handler

`func_151603FC` uses slot 12 of `D_8008B0F0` to call `func_15162B28` at 0x15160468. The handler interprets the payload copied to record + 0x18 by [the stage threshold factory](2851-game-stage-threshold-factory-match-20261203.md). It writes a byte to owner + 0x2F. It holds the low value, ramps up, holds the high value and ramps down. The three threshold comparisons are strict.

When the stage changes, the new stage selects a signed tag. A tag of -1 skips the call. Tags 0 and 1 select `func_15162EF8` and `func_15162F50` through `D_8008B364`. The callback receives the record before the timer advances. The handler then adds `D_800BE9A4` and repeatedly subtracts the period while the timer exceeds it. Equality retains the final sample. The return value is 1.

## Match evidence

- The 56-byte frame and 244-word body match retail. C emits 240 words directly. Guards at offsets 0x10 and 0x300 change the previous-stage register from a2 to v1 at its load and comparison. The pair at 0x17C and 0x180 exchanges the independent FCSR restore and the stage constant load. The rising ramp explicitly reloads the stage in the branch delay slot.
- The four relocations and the padded bytes agree with assembly at five link layouts. Checks cover both original assembly inclusions in the translation unit. All 77 other functions in the object, 1,454 other objects, 5,947 other named functions and 189,088 protected bytes stayed unchanged.
- The MIPS replay enters through the dispatcher's actual slot lookup and compares 2,560 scenarios across retail, raw, postprocessed, padded and linked instructions. It checks ordered writes, callback destinations, arguments, timing and the returned value. It exercised 167 of 244 instructions. The tests model valid byte conversions, positive periods and tags -1, 0 and 1. Callback bodies were simulated and their installed bytes checked independently.
- Native 32-bit replay passed at -O0, -O2 and -O3 and caught six mutations. Hardware and gameplay remain untested.
- Private and production Make agree with the predicted ELF. Production SHA-256 is `fede5c3ed5768757b4067349ca0ba9905bb84eb333f03009979b81f3248b28f2`. The private archive `transition-qualified.zip` has SHA-256 `9c0ca730af30518680e026cd7c3a55744fdc36f81a54d6e9826b80d58a2beea5`. Removing an extra blank line at EOF left the compiled object byte-identical.

The recount gives 5,178 / 5,527 overall (93.69%) and 4,505 / 4,854 Game (92.81%). Another 73 matches reach 5,251.
