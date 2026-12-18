# 3225 - Height mesh simulation

`func_150D0730` and `func_150F5310` call `func_151827D0` at 0x150D0740 and 0x150F531C. The routine samples four player slots at each interior point. It doubles contributions for type 75 and retains the last contributing player for positional audio.

Each channel runs three passes. The first loop truncates the two neighboring height differences separately, adds the preset bias and player force, then damps the velocity. The second loop advances the heights. The two end heights remain fixed. A downward velocity below -30 with a contributor can trigger sound when the preset cooldown is zero. The countdown byte shares storage with the last byte of the 24-byte preset.

## Match evidence

- IDO emits all 291 words in a 352-byte frame with 29 relocations and no patches. The 39-element force array uses indices 1 through 38. Five link layouts matched independently assembled retail code. All three neighbors retained identical compact and padded code and relocations after the shared field names changed.
- Both caller slots and all three helper slots matched. With helpers simulated, 32 guest cases reached all 291 instructions and compared public writes and calls across retail, compact, padded and linked code.
- Native 32-bit replay at -O0, -O2 and -O3 matched the guest sample arrays, cooldowns and helper calls. All six mutations were rejected. The test used a shared address for the cooldown and preset byte. No gameplay or hardware test was performed.
- Private and production Make agreed with the predicted ELF across 1,455 objects. All 5,947 other functions and 189,088 protected data bytes stayed fixed. Production SHA-256 is `c49397cec975200e1f8ea3c2da2165b1bbf974868edfb347d79e430c9bfce2a2`.
- The sibling port contains generated references to the routine. This change is confined to the decompilation and its tests.

The recount gives 5,189 / 5,527 overall (93.88%) and 4,516 / 4,854 Game (93.04%). Another 62 matches reach 5,251.
