# Game actor debris scheduling

[emitActorBurstAndDebris](../../conker/src/game/generated_1E73B0.c#L298) (func_151BA518) emits 707 of 715 instructions directly, up from 673 in [Note 3877](3877-game-actor-debris-20261223.md). The matrix pointer replaces the unused padding word. Translation and scale outputs are scoped to the decomposition call. The rotation remains live for the debris. A separate sample holds the first random draw before scaling. This recovers all 16 matrix setup positions and 18 descriptor stores while retaining the 488-byte frame.

Eight guards remain at +0x2DC through +0x2F4 and +0x300. IDO writes the owner ID in the first draw's delay slot and schedules the 200.0f multiplier before loading D_800AA7D0. Retail stores the ID before the call, leaves the delay slot empty and loads the step first. The remaining differences are a permutation of the same instructions and bindings.

## Verification

- Run `python3 -B scripts/verify-150c01dc-impact.py` after building. It checks the eight remaining offsets, 99 relocation sites, all 2,860 linked bytes and the caller sequence at 0x1507D930 including the call from func_1507D754.
- The Note 3877 fixtures replayed 1,024 optional piece combinations and 24 disabled cases on each of retail, raw and padded MIPS. Cases alternate direct entry and the caller window. All descriptor and helper traces agreed. Native SDK32 checks passed 1,048 cases each at -O0 and -O2 and rejected mutations of the initial rotation and final resource ID. These checks use modeled helpers and do not verify rendering.
- All 55 other functions in the primary compact object retained their raw bytes and relocations. The separate impact spread unit built alongside it. The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,984 guard rows remain across 935 Game, 56 Init and one Debugger function.
