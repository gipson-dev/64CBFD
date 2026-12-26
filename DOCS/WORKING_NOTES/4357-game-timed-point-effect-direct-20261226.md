# Timed point effect directly from C

[Note 2802](2802-game-timed-point-effect-guarded-match-20261201.md) established the callback contract for func_15156B54. Its native name is submitTimedPointEffect. The dispatcher func_15149264 passes the owner through slot seven of D_8008A4E8.

Indexing the point table directly removes the row, point and three floating temporaries. The point helper and the header draw run before the coordinate reads. The final random draw precedes both timer range reads, so callback mutations remain visible. The timer uses the signed base plus an unsigned remainder. The original six-byte header copy still includes an unwritten byte.

IDO emits the retail 112-byte frame and all 116 words with eleven relocation sites. All 36 guards are removed. The other 25 functions retained their bytes and relative relocations.

## Verification

Run `python3 -B -m unittest -v tools.tests.test_game_timed_point_effect_direct` from the configured Linux checkout. The live test uses the original provider model and leaves the historical qualification snapshot intact.

- The unpadded function agrees with the production object. Its bound instructions and the linked ELF agree with the prepared image at 0x184004.
- Guest execution covered 1,544 cases per image, 96 connected executions with the original consumer or dispatcher paths, and a separate zero-divisor break check. The undefined C division case is excluded from native tests.
- The native 32-bit fixture passed 4,632 cases across -O0, -O2 and -O3. All seven deliberate changes failed, including moving coordinate reads ahead of the third draw. No rendered gameplay or hardware test.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings and six pointer diagnostics in neighboring routines remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,089 guard rows remain across 1,186 functions, including 1,127 Game, 58 Init and one Debugger function.
