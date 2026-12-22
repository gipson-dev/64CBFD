# Record detachment - 2026-12-22

The lifetime dispatcher func_1513C060 reads the removal callback index from record +0x81. D_80089CA8 slots 1 through 3 call these routines. Each returns zero, so the dispatcher skips its immediate func_1516972C call.

| Slot | Function | Game source | Link cleared relative to owner |
| --- | --- | --- | --- |
| 1 | func_151AB180 | generated_1D6E80.c | +0x70 |
| 2 | func_150C5EFC | generated_F3270.c | +0x58 |
| 3 | func_150C682C | generated_F3BA0.c | +0x6C |

Each callback uses a payload view starting at owner +0x58. This preserves the otherwise unused pointer addition that previously blocked conversion. After clearing the link it clears record +0xB0, sets flag 2 and calls func_1513F6C0 to reset both callback bytes. The linked code assumes a valid owner.

## Checks

- Discarded an initial comparison that retained assembly includes. Rebuilt with assertions requiring each C definition and excluding its assembly include. All 17 words per routine matched after resolving one call relocation each. No guards were added.
- Ran 18 direct MIPS cases and 18 expiry cases through the retail dispatcher and callback setter. Checked event order, flags, return behavior and full record and owner buffers.
- Ran 393,216 native calls at -O0 and -O2 with 65,536 flag patterns per callback per build. All 18 mutation controls failed as expected. Position and sound owner cleanup regressions passed.
- Actual Make preserved all 1,475 object hashes, the map, guard CSV, all 189,088 protected data bytes and ELF SHA-256 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. Only these three rows changed language in the overall and Game CSVs.
- All 5,556 converted functions match the linked image. Independent US ROM reconstruction yielded 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
