# Bomb animation

The state 38 interaction callback `updateBombLifecycle` (`func_150C3230`) selects animation 0 when free and 1 when held, except for holder kinds 0x1F9 and 0x1FB, which select 2 and 3. Naming the three held states in the holder branch restores IDO's branch delay slots and removes the [three guards](3959-game-bomb-lifecycle-20261223.md) at +0x13C, +0x148 and +0x14C.

## Verification

- `python3 -B scripts/verify-150c3230-bomb.py` now requires a guard-free match across all 209 words after binding 25 relocations. Only those three words changed in the compact object. All 17 neighboring bodies and all symbol and relocation records stayed unchanged.
- Each of retail, raw IDO and linked code passed the same 400 dispatch cases with controlled services. Checks cover the holder, release, fuse, event payload and cleanup. Five instruction mutations failed.
- The script now includes native 32-bit tests with 100 cases each at -O0, -O2 and -O3. Changes to the timeout comparison, health clamp, event code and default animation all failed.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 4,003 of 5,246 direct matches (76.31%). Overall, 4,605 of 5,919 match directly (77.80%). The remaining 1,314 guarded functions use 93,102 rows.
