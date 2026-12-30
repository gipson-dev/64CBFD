# Game menu resource header

[initializeMenuResources](../../conker/src/game/generated_215960.c#L2028) chains the first vertex's red and green clears. IDO retains the retail byte write order and selects the original header pointer registers at words 124, 126, 127 and 128. The 0xEF command now loads through t9 at word 104, which adds one guard. Word 106 uses that register for the flag update. The two volatile stores retain their order.

The [regression check](../../scripts/verify-menu-resource-scheduling.py) protects both header updates. Five guards still bind fixed KSEG0 addresses. After binding, 138 of 142 words match directly, up from 135 in [Note 4685](4685-game-menu-resource-scheduling-20261228.md). Words 41, 104, 106 and 107 differ. The frame is unchanged at 112 bytes.

## Checks

- Retail, raw and fitted code reached every word in 74 cases per stream. The selector window passed 370 cases per stream. Retail and fitted code agreed across 154 first-access cuts and 154 sparse cases. The native harness passed 100 cases each at O0, O2, O3 and LTO. These tests model engine services.
- Eight raw and eight fitted GNU rebased links passed with fixed KSEG0 addresses. All 26 neighboring functions and 1,475 production objects stayed byte-identical. The independent and production ELF files agreed. The complete 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
