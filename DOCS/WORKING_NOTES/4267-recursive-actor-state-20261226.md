# Recursive actor state dispatch

## Game

`func_1506045C` (`dispatchActorState`) now emits all 199 words and 14 relocation sites directly from C. [Note 2243](2243-game-recursive-actor-state-dispatch-guarded-match-20261110.md) documented the remaining branch at +0x20C. Giving the full overlay byte its own unsigned local for the presence check lets IDO test t0 instead of a1. The following comparison still masks bit 7. Only that branch word changed in compact code. The recursive call, original 80-byte frame and state restoration are unchanged.

## Verification

- `scripts/verify-recursive-actor-state.py` checks fresh IDO output against the production object and the bound instructions against the linked and retail Game images. All 199 words were visited in 3,384 guest cases. These exercise overlay selection, recursion, timers and helper-induced state changes against the independent model.
- The three caller windows at 0x1504EF68, 0x1505F6F4 and 0x1505FEA8 passed 600 full state and access trace comparisons, covering all 22 window words. Inputs were staged at window entry. The complete parent algorithms and external helper implementations are outside these checks.
- SDK32 builds with UBSan and strict aliasing disabled passed 2,926 cases each at -O0, -O2 and -O3. The 458 extended actor-index cases run only in the guest.
- All 92 neighboring compact functions retained their instructions and relative relocations. IDO still reports pointer/integer warnings at lines 199 and 2368 of game_83300.c, outside this function.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C slots match without drift. Assembly inventory remains 132. The complete 67,108,864-byte US ROM reproduced SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,282 guarded functions use 92,682 rows.
