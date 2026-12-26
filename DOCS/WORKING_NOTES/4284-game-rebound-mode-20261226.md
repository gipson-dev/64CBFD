# Game rebound mode

## Game

[Note 3886](3886-game-rebound-callback-20261223.md) identified `func_15139578` (`applyGroundReboundEffect`) as slot 9 in the contact callback table. Comparing the floating mode with integer zero preserves the floating comparison and lets IDO schedule the zero load after the mode-2 branch. All 124 words and eight relocations now match directly. The 96-byte frame and 58 compact neighbors are unchanged.

## Verification

- `scripts/verify-game-rebound-mode.py` verifies the unguarded compiler output, linked image, single aligned callback pointer and absence of direct Game jumps to the callback.
- The local slot-9 replay from Note 3886 compared retail, raw and padded code in 582 guest cases and ran 512 caller cases across both parents. The SDK32 replay passed 582 cases per profile at -O0, -O2 and -O3. Six compiled controls caught changes to the velocity threshold, unsigned remainder, mode, point height, duration and return value. These tests model RNG and effect providers. They do not cover visible gameplay.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress. Existing duplicate recipe and pointer/integer warnings remain. All 5,919 linked C functions match without drift. The inventory retains 132 assembly slots. Independent US ROM verification matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The 1,253 guarded functions use 92,516 rows across 1,187 Game, 60 Init and six Debugger functions.
