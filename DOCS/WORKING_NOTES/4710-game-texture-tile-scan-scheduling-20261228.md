# Game texture tile scan - 2026-12-28

[findTextureTileRun](../../conker/src/game/generated_1C2C60.c#L113) (func_15195868) now emits 66 of 71 words directly. The current opcode is checked before the loop advances to the first tile size. A separate IDO -Wo,-nordstore compilation supplies only this function. The other 68 functions in the default object retained their code and symbol extents. The raw owner manifest now records the new default scanner and text hashes. All default relocations and the validated literal pool are unchanged.

[Note 4698](4698-game-texture-tile-scan-scheduling-20261228.md) needed 21 guards. The remaining five reverse equality operands at words 15, 17, 23, 25 and 27. Both D_800B0E58 bindings and the eight-byte frame match. No register remapping remains. The wildcard still reads the image address and resource table. The pair scan still fetches both opcodes on its final iteration.

[Verification](../../scripts/verify-texture-tile-scan.py) checks the selected Make profile, the complete raw function digest, the five ledger rows and the linked slot. All 78 instruction contexts converged in 78 transfers. The guest checks passed 636 cases per body, 145 fault prefixes, 144 cases per body across two caller windows and 108 rebase cases per body across three layouts. SDK32 passed 12,288 finite-stream cases per profile at -O0, -O2 and -O3 with trapping UBSan and eight effective negative controls. Sparse addresses and fault order are guest checks.

A separate private trial of func_1517A3A0 with -Wo,-no_const_in_reg left 12 differences across 169 words. Check the sync byte at stack offset 0x57 versus 0x43 and the D_800DD450 low relocation before considering adoption. For func_1502EEF4 the 74 rows include unchanged input checks. Counting only the 27 different words would overstate progress. Neither function changed.

Compared with 092bf499e all 1,475 production objects stayed byte-identical. Independent and production links preserved the entire ELF including 20,292 symbols, map, binary and progress CSV. The assembly audit retained 132 entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
