# 3619. Actor steering, 2026-12-21

`func_15056B08` in `conker/src/game_83300.c` updates scripted movement, selects targets, projects a view for actor 0x9E, advances waypoints and adjusts heading and pitch. Eight calls across five owners pass an actor address and ignore the result. The owner now declares a void routine taking a struct127 pointer. The four other translation units retain local declarations, including older integer address and return types. These agree at the 32-bit call sites for this use but still need type unification before host reuse.

## Source and verification

- The scan width stays 32-bit when tripled. Narrowing it to a byte caused 50 failures in an earlier 4,096-case test. Waypoint entry zero holds bounds. The path cursor wraps as a byte before the remainder. Pitch uses signed 16-bit division.
- GCC warns about possible uninitialized goal coordinates. Mode 9 always selects an actor. Clearing checkPath requires the target block to have set all three coordinates. If checkPath remains set, every mode except 9 assigns the three coordinates in the target or path branch.
- IDO produces 1,601 words with a 376-byte frame. The ledger guards 539 source positions and inserts four words for the radius register split and three delay-slot schedules. The schedule tool checks compiler code and relocation fingerprints, 2,064 register input relationships and the branch paths. This is a guarded match.
- The unguarded code matched 8,192 emulated cases with controlled helpers, all 40 call sites and a per-call memory access diagnostic. The 32-bit UBSan harness matched 48,300,032 bytes of actor and attachment outputs at each of -O0 and -O2. Neither harness tests live gameplay.
- The standalone link matched all 6,420 bytes at US ROM 0x83FB8. All 1,010 neighboring text relocation tuples stayed intact. Full image prediction, independent Make and production agree. The audit checked 1,455 objects, 5,914 other functions and 189,088 protected bytes across 720 owners.
- Tools commit `89691b78` contains the schedule, guest and native checks. The production ELF SHA-256 is `3cdc83894386eb860e1faab751bec682026652e522fce9922aef7a4d5af2c24b`. This change is confined to the decompilation and its tools.

Six Game functions remain. The shortest is `func_150918EC` at 1,995 words.
