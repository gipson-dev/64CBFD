# Game actor step scheduling

[dispatchActorSteps](../../conker/src/game/generated_A9260.c#L182) (func_1507C22C) emits 57 of 62 instructions directly, up from 55. IDO hoists the end address from the loop and places both gate-address additions at their retail offsets +0x38 and +0x3C. The five remaining guards permute independent address setup instructions. The 48-byte frame is unchanged. The scan excludes slot 25, as documented in [Note 800](800-game-actor-step-dispatcher-recovery-and-match-20261003.md).

The sole direct Game call at 0x1502C17C passes zero. Its [declaration](../../conker/src/game/generated_58F80.c#L237) now agrees with the definition, void func_1507C22C(s32 mode). All 38 raw functions in the caller object retained their bytes and bindings.

## Verification

- Run `python3 -B -m unittest tools.tests.test_game_actor_step_dispatcher tools.tests.test_game_actor_update_pass_match` with the local US build. Tools commit [4bd65772](https://github.com/gipson-dev/64CBFD-Tools/commit/4bd657721b63c0e17137718ef44ebd26b5b32948) restores the dispatcher fixture setup and separates the old caller experiment from the installed caller. The tests check fresh IDO code against both fitted objects, including all five dispatcher guards, the caller's 88 guards and one insertion, plus both linked ROM slots.
- All 23 tests passed at the default settings. The 11 dispatcher checks also passed at -O0 and -O3. Across 1,024 guest cases, raw and retail MIPS agreed on actor memory and callback traces (2,129 predicate calls and 4,712 updates per stream). Modeled callbacks changed the current record, the next actor and the global override. Gameplay remains untested.
- All four other functions in the dispatcher object retained their raw bytes and relocations. The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Make still reports duplicate recipes. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,968 guard rows remain across 935 Game, 56 Init and one Debugger function.
