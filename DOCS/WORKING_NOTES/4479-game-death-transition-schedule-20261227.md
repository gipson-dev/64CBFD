# Actor death transition switch schedule

[startActorDeathTransition](../../conker/src/game_A9D90.c#L123) (func_1507CD64) now emits 245 of 253 words directly. Expanding each case onto separate lines lets IDO reproduce the assignment and branch delay order in the switch. The C file compares equal after splitting on whitespace. The reason order, modes, event dispatch, actor cleanup and sound selection described in [Note 3879](3879-game-death-transition-20261223.md) are unchanged.

Sixteen guards were removed. Eight remain between offsets 0x110 and 0x134 for the reason reload, mode initialization and branch before dispatch. The 96-byte frame and all 33 relocations are preserved.

## Verification

Run `python3 -B -m unittest -v tools.tests.test_game_death_transition_schedule` with tools a2b56dbf. It independently recompiles the owner, checks every remaining changed word and binding, rebases all 17 jump destinations from raw text offsets and compares the table at 0x8009B690 and linked function with retail.

Private copies of the Note 3879 fixtures exercised the current body. Retail, raw IDO and padded MIPS each passed 2,774 cases. Native 32-bit runs passed 4,896 cases each at -O0 and -O2 and caught both slot-boundary and sound-choice mutations. These checks use instrumented helpers. Gameplay was not tested.

The complete 16-function object, all 1,475 production object hashes, ELF, map, binary and progress CSV matched the prior build. Existing duplicate Make recipe warnings remain. The 67,108,864-byte US ROM passed byte comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 88,093 guard rows cover 1,021 Game, 57 Init and one Debugger function. The compiler-only count remains 4,840 of 5,919. All 5,919 linked C functions match with zero drift. The assembly audit retains 132 slots.
