# Trail spray guard reduction

[Note 3916](3916-game-trail-spray-20261223.md) describes the state-zero trail callback at 0x150D3F34. Its builder func_150D4D58 now has the native alias emitStateZeroTrailSpray. Moving the byte clear at packet offset 0x60 after the store to 0x66 recovers the retail order at +0x1A8 through +0x1B8. The six stores cover disjoint fields in the same local packet before the next helper call. At +0x1BC the raw instruction now clears 0x60. The remaining guard still restores the palette address calculation and its D_800A09C0 low relocation. All other raw words and all raw relocations stayed unchanged.

The function has 243 words, a 264-byte frame, 28 relocation sites and 62 guards, down from 67. Run `python3 -B scripts/verify-game-trail-spray.py` in the configured Linux build environment to compare raw IDO output, guard offsets, relocation targets and the linked slot against the US image.

The private Note 3916 harness ran against the new source, raw object and fitted object. Retail, raw and fitted MIPS agreed on 264 cases, 132 through the caller. All 3,960 packets matched across 443,520 bytes. Native 32-bit builds at -O0 and -O2 reproduced the 983,136-byte trace and rejected both motion and yaw mutations. The trace also matched the archived baseline. No gameplay or hardware test.

All 11 neighboring functions retained their instructions and relative relocations. Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. The existing duplicate recipe and sqrtf intrinsic warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,221 guard rows remain across 1,191 functions, including 1,132 Game, 58 Init and one Debugger function.
