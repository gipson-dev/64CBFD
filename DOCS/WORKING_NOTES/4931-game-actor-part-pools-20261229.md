# Game actor part pools

Four strict IEEE units share the existing PointSpawn161520 layout. Each now emits six contiguous retail coefficients for drag, angle, speed and spin. Native builds retain the named drag and angle reads. The dispatcher signatures and effect order are unchanged.

| Function | Source | Pool | Words | Guards before | Guards now |
| --- | --- | --- | ---: | ---: | ---: |
| func_15139D74 | [Default](../../conker/src/game/translation_units/default_part_burst.c) | D_800A4920 | 310 | 36 | 28 |
| func_1513A6E0 | [Four parts](../../conker/src/game/translation_units/four_part_burst.c) | D_800A4970 | 310 | 36 | 28 |
| func_1513ABB8 | [Types 8 and 9](../../conker/src/game/translation_units/paired_part_burst.c) | D_800A4988 | 320 | 30 | 22 |
| func_1513B0F8 | [Type 16](../../conker/src/game/translation_units/two_part_burst.c) | D_800A49A0 | 311 | 17 | 9 |

The remaining 87 guards cover register assignments and save order. Each frame is 464 bytes. The final function retains three words of trailing alignment. Run python3 -B scripts/verify-actor-part-bursts.py to check the register mappings, prologue save pairs, relocation order, linked slots and pools across seven units. Make rejects drift in the twelve literal references per new unit. Private tests rejected 72 corrupted factors and addends.

## Verification

- Each routine passed 256 cases through the retail dispatcher on retail, raw and fitted code. The four traces contain 32,685, 42,401, 21,736 and 21,793 words respectively. The native fixtures matched at O0, O2 and O3 and rejected lifetime and pitch mutations. Helpers were modeled.
- All 61 other fitted functions were unchanged. Only game_161520.c.o changed among 1,475 production objects. Symbol and string table ordering accounts for all 615 changed ELF bytes. The map, binary and progress CSV are unchanged. The existing pointer and integer warning at game_161520.c line 677 remains outside these routines.
- All 5,919 converted functions match. The 67,108,864-byte US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The ledger contains 72,973 modifying rows and 2,851 checks.
- Evidence is under conker/build/asm-4931-private. This N64 build change makes no host gameplay claim.
