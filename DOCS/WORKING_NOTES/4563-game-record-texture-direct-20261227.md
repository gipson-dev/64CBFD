# Game record texture direct match

[drawRecordDisplayList](../../conker/src/game/generated_185560.c#L236) (func_151582C8) completes the [partial recovery in Note 4557](4557-game-record-texture-schedule-20261227.md). Indexing D_800A4AC8 as two-word rows and separating the mask into 0x80000, 0x400 and 0x2800 restores both pairs of loads and the remaining register choices. All 177 instructions and 18 relocation sites now match directly. The frame is 112 bytes. The final ten guards were removed.

## Verification

- The [renderer regression](../../scripts/verify-record-texture-schedule.py) now requires the same public access order as retail. The two former read-order exceptions are gone. All 512 guest cases, 64 connected color-helper cases, 24 dispatcher cases and 1,371 SDK32 executions passed. A changed texture mask failed as expected.
- Old and new compact owner profiles both passed the literal check. Changing an instruction in the renderer or a neighbor rejected each profile. Function extents, relocations and all other compact instruction bytes were unchanged.
- All 1,475 production object hashes, the ELF, map, binary and progress CSV stayed identical. All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The build still reports duplicate Make recipes and four unrelated cleanup pointer warnings. No gameplay or hardware testing was performed.

85,296 guard rows remain across 953 Game, 56 Init and one Debugger function. Compiler-only matches now total 4,293 Game, 436 Init and 180 Debugger.
