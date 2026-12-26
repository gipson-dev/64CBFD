# Point effect descriptor initialization order

[Note 2803](2803-game-point-effect-descriptor-guarded-match-20261201.md) established the contract of func_15156D24. Its native alias is initializePointEffect. The timed effect callback recovered in [Note 4357](4357-game-timed-point-effect-direct-20261226.md) passes the selected point and an unsigned slot byte at 0x15156C20.

Reordering independent constant assignments moved the count, angle and byte stores into their retail register sequence. The stores remain between the initial position copy and the first random draw. No fields were added or removed. IDO now emits 150 of 156 words directly, with the 168-byte frame and all 17 relocation sites intact. Six guards exchange two immediate loads and two pairs of independent byte stores.

## Verification

Run `python3 -B -m unittest -v tools.tests.test_game_point_descriptor_live` from the configured Linux checkout. This test uses the live source and the original model without modifying its historical evidence.

- The symbolic comparison of words 14 through 44 checks register state, stack contents and public accesses. The bound object and linked ELF match all 624 bytes at prepared offset 0x1841D4.
- Guest execution compared raw IDO and retail across 956 cases each. The connected check ran 96 executions with original random routines and constructors, including entry through the timed caller. The guest model checks the entire 144-byte descriptor.
- Native 32-bit tests passed 933 cases each at -O0, -O2 and -O3. Changing any of seven initialized fields from 255 to 254 failed the fixture. No live gameplay or hardware test.
- The other 25 functions retained their bytes and relative relocations. Independent padding and assembly reproduced the production object.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings and six pointer diagnostics in neighboring routines remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,079 guard rows remain across 1,186 functions, including 1,127 Game, 58 Init and one Debugger function.
