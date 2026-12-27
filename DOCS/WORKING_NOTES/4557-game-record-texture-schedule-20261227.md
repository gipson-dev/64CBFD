# Game record texture schedule

[drawRecordDisplayList](../../conker/src/game/generated_185560.c#L236) (func_151582C8) applies the record's render state before emitting the matrix and display list. Its low texture mask (0x2C00) and high bit (0x80000) combine to 0x82C00. Reading the two entries of the texture pair in index order leaves their OR unchanged.

IDO emits 167 of 177 words directly, up from 136. The remaining ten guards cover two independent load pairs, mask scheduling and temporary registers in the arguments to func_15142FBC. All 18 relocation sites stay fixed. The compact owner check accepts the new text and function hashes together. Both old and new profiles passed, and changing an instruction inside or outside the renderer rejected each profile.

## Verification

- [Renderer regression](../../scripts/verify-record-texture-schedule.py) compares direct IDO and retail across 512 cases, 64 with linked color helpers and 24 dispatcher cases. The access comparison allows only the two specific read swaps. SDK32 passed 457 cases at each of -O0, -O2 and -O3. Changing the mask to 0x2400 failed as expected.
- All 1,475 production object hashes, the ELF, map, binary and progress CSV stayed identical. All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The build still reports duplicate Make recipes and four pointer/integer warnings in unrelated cleanup calls in the same file. No gameplay or hardware testing was performed.

85,475 guard rows remain across 959 Game, 56 Init and one Debugger function. Compiler-only matches remain at 4,287 Game, 436 Init and 180 Debugger.
