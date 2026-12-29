# Game target selection address

[selectVisibleActorTarget](../../conker/src/game_83300.c#L2766) (func_1505DADC) now adds the slot index to the actor table using typed pointer arithmetic. IDO keeps the table base in s5, matching words 31, 34 and 45 directly. The original selection order, visibility test and 25-slot limit are unchanged.

This reduces the [previous 31 guards](4390-game-target-selection-guards-20261226.md) to 28. Of 179 words, 151 now match directly. The [verifier](../../scripts/verify-game-target-selection.py) checks 13 saved-register substitutions, the exchanged inputs of the unsigned address addition at word 39 and 14 visibility argument scheduling differences. All nine relocation sites and the 240-byte frame agree.

## Verification

- The private guest harness used the call and delay slots at 0x15058D10, 0x15064270 and 0x1506C8F8. Retail, raw and fitted code each passed 900 cases covering the returned slot, heading, actor memory, saved registers and query order. Angle and collision helpers used controlled responses.
- Native 32-bit O0, O2 and O3 builds each matched the guest results for 900 cases and detected all three mutations covering pitch, obstruction equality and stunned preference.
- The private 89-function object and linked ELF matched production. The production rebuild preserved all 1,475 object hashes, ELF, map, binary and progress. All 5,919 converted functions still match. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- No PC port or assembly edits were required. Gameplay and hardware were not tested.
