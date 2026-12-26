# Game overlay reset

## Game

[Note 205](205-game-per-slot-state-reset-match-20260926.md) documented an extra floating zero load in retail. In `func_15181DC8` (`resetPlayerOverlayState`), assigning integer zero to the rate and float zero to the amount and offset pair makes IDO emit both loads. This removes the inserted word and store rewrite. All 20 raw words and eight relocations match, and the 27 neighboring compact routines are unchanged.

The two callers in `game_A9D90.c` pass a player index during local respawn and at the end of the shrinking transition. The routine clears only that view's rate, amount, two offsets and active byte.

## Verification

- `scripts/verify-game-overlay-reset.py` compared the linked Game section to retail and checked the entire surrounding 4 KiB page in 64 guest cases. SDK32 passed all four views at -O0 and -O2. Omitting each store individually failed as expected in both profiles. These are isolated routine tests.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The inventory retains 132 assembly slots. Independent US ROM verification matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The 1,254 guarded functions use 92,540 rows across 1,188 Game, 60 Init and six Debugger functions.
