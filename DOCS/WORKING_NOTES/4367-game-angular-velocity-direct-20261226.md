# Three-axis angular velocity update directly from C

[Note 1957](1957-angular-velocity-approach-guarded-match-20261101.md) documented the guarded version of func_15116D7C. Its native name is updateAngularVelocity.

One axis index selects the angle, current velocity and desired velocity. Comparing the current velocity first restores the retail load order. The signed step is scaled by 1/256. Only the subsequent angle update uses the tick count. Each angle receives at most one 360-degree correction per call.

The existing compiler profile emits all 74 words and both relocations without the 14 guards. The other 82 functions kept their raw bytes and relocations. The guest suite reached 72 words. Duplicate instructions at offsets 0xA0 and 0x100 were checked by value.

Run `python3 -B scripts/verify-game-angular-velocity.py` under WSL. It verifies the compiled object, linked slot and retail bytes. The callback installer selects table row 75. Two indirect caller windows passed 128 cases. The model also checked 4,608 cases across three address layouts and 109 access interruption points. Native32 with UBSan passed 2,048 cases per profile at -O0, -O2 and -O3, rejecting eight incorrect implementations per profile. No live gameplay or hardware floating-point exception testing was performed.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,017 guard rows remain across 1,177 functions, including 1,119 Game, 57 Init and one Debugger function.
