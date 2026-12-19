# Note 3383 - Actor transition loop

## Recovery

Replaced the zero-return placeholder in `conker/src/game_A9D90.c` with a void update loop. The sole direct retail call is in `func_15018DFC` and does not consume a result. The loop tracks per-view fades, processes input and advances actor states. The state field at +0x126 uses signed halfword reads for elapsed time. An explicit zero comparison keeps the initial state in the same register throughout the dispatch.

## Verification

IDO -O2 -g3 matched all 260 words for ROM [0xA9DAC, 0xAA1BC) without added guards. The isolated and production builds compiled one owner and matched predicted ELF `d22fadd18f2d2ac307f99499100f2e38d2b634cbea4364c7edb9c86611d61f3f`. The audit preserved 5,925 other functions, 1,454 other objects and 189,088 protected bytes.

Tools commit `eb5481ee` checks the retail slot and 3,024 guest cases. Native 32-bit builds at -O0 and -O2 passed the same cases. Checks cover null slots, fade completion, input suppression, signed timer overflow, and player versus nonplayer transitions. Helpers are modeled. Gameplay and hardware remain untested.

Total 5,337 / 5,515 (96.77%). Game 4,664 / 4,842 (96.32%). All 178 remaining differences are in Game.
