# Game display sprite slot direct match - 2026-12-28

[spawnCameraDisplaySprite](../../conker/src/game/generated_1A6360.c#L231) (func_15179600) now emits all 108 words and 14 binding sites directly under IDO. Moving the independent X and Z assignments before the two clears eliminates both temporary register cycles from [Note 2723](2723-game-display-sprite-slot-match-20261126.md). No calls cross the moved assignments. The randomized height path still draws one additional value, and successful allocation still reloads the current slot before storing the object.

## Verification

- Run `python3 -B scripts/verify-display-sprite-slot-direct.py` under Linux with the US image and production build available. The test compares raw and fitted objects for this function, binds the raw code and checks it against the ELF and original image. The frame remains 248 bytes.
- All 108 words executed across 856 guest cases. All 127 memory access fault prefixes retained identical private state. The installed fill loop passed 320 cases with 944 sprite calls. This covers the mode 1 population path only.
- At -O0, -O2 and -O3 the 32-bit native harness passed 4,096 cases per profile. All 11 negative controls were detected. Native comparisons cover 109 initialized descriptor bytes. The guest model checks all 168 bytes. No gameplay test was run.
- All 761 native aliases are distinct. Existing duplicate Make recipe warnings and the native return warning in func_1519E8F8 remain.
- Compared with 743fc2e53, all eight other raw functions in the owner kept their bytes and relocations. Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV.
- All 5,919 linked functions match with zero drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
