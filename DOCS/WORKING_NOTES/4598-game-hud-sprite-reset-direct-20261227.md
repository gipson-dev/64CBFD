# Game HUD sprite reset direct match

[resetHudSpriteKindsAndCooldown](../../conker/src/game_BC510.c#L47) (func_1508F060) now emits all 17 instructions and eight relocations directly from C. This retires the nine guards from [Note 118](118-game-selected-state-block-reset-match-20260926.md).

The water-entry path calls the reset at 0x150236E4. Each of six 16-byte sprites loses only its kind byte at offset 13. The shared cooldown then clears. IDO peels the first two iterations and emits the remaining stores in row order 3, 4, 5, 2. The first two stores now use D_800D2460 plus 13 and 29, resolving to the former aliases D_800D246D and D_800D247D.

## Verification

- Run [verify-hud-sprite-reset.py](../../scripts/verify-hud-sprite-reset.py) after building. It compares fresh IDO output with the fitted object and resolves the relocations against the US image and linked ELF. All 256 MIPS cases checked the write sequence and surrounding bytes. Native SDK32 with undefined behavior traps passed 256 cases each at -O0, -O2 and -O3. Each rejected a five-row mutation. Live gameplay remains untested.
- The other 17 routines in the fitted object stayed unchanged, including the separate HUD compiler profile. Production matched the predicted object and all 1,474 other object hashes. The independently linked ELF and production ELF matched the previous build byte for byte, including 20,292 symbols. The production map, binary and progress CSV stayed identical. IDO still reports pointer warnings in neighboring code.
- All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,943 guard rows remain across 933 Game, 56 Init and one Debugger function.
