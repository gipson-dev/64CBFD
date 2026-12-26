# Context 2 height query directly from C

[Note 427](427-game-signed-xz-coordinate-query-match-20260928.md) recovered `func_15045714` (`queryContextTwoHeights`). Its first call selects context 2 before reading X and Z. The definition in generated_13BB20.c takes one s32 and returns void. Giving generated_71820.c the same declaration lets IDO reload the position pointer into v0. This removes the three guards at +0x20, +0x2C and +0x30.

All 27 words and both calls match. The other 42 raw functions retained their bytes and relative relocations after assembly processing. Independently padding and assembling the object reproduced the previous production object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV.

Run `python3 -B scripts/verify-game-height-query.py` with Unicorn available. The verifier compiles the processed source and checks the fitted object, ELF and retail slot. It runs 300 guest cases across call sites 0x150457D0, 0x1504627C and 0x15046514. The context stub changes coordinates and clobbers temporary registers before the query. Native SDK32 tests cover every 16-bit selector at -O0, -O2 and -O3 with UBSan and reject wrong-axis and wrong-context controls. These checks use finite coordinates within signed 16-bit conversion range. They model both helpers and cover caller windows only. No live gameplay was tested.

Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,471 guard rows remain across 1,213 functions, including 1,152 Game, 59 Init and two Debugger routines.
