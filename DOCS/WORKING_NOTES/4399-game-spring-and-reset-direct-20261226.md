# Direct matches for the angular spring and sequence reset

Two Game callbacks now match from IDO without the previous 19 scheduling guards. Both retain mapped inputs for native builds. Make checks each literal's bits, extent and relocation sites before binding the original address. Run `python3 -B scripts/verify-game-spring-and-reset.py` under WSL to compare fresh code and bindings against the production objects, ELF and retail bytes.

## Angular spring

`func_150C4D20` (`updateAngularSpring`) now uses the 0.1f literal at D_800A03F4 for both oscillation and the flag increment. All 95 words and ten bindings match with the existing 72-byte frame. Six guards were removed. See [Note 2249](2249-game-angular-spring-update-byte-match-20261110.md).

The private replay compared 844 guest cases, 138 fault prefixes, 48 registration windows and 144 callback pairs. Another 512 pairs exercised the original trig helper. Sound was modeled. The guest run visited 94 words. Both normal branches bypass the duplicate comparison at 0x150C4E70, which was verified statically. Native SDK32 tests passed 832 cases at each of -O0, -O2 and -O3 with UBSan. The callback result is ignored at the two invocation sites.

## Sequence reset

`func_1501D044` (`resetSequenceState`) captures 999.0f at D_800969C0 before indexed stores. Its 100 words and 75 bindings match with the original 24-byte frame. Thirteen guards were removed. An initial in-place literal shifted six neighboring functions' pool references. Isolating the function in sequence_reset.c with shared declarations in game/sequence_reset.h preserves all 56 neighbors. The no-unroll profile and the two existing unrolled overrides are unchanged. See [Note 1464](1464-sequence-state-reset-installed-guarded-match-20261016.md).

The reset oracle passed 640 guest cases, 128 cases with the original actor-table helper and bounded zeroing, and 119 fault prefixes. All 100 words executed. The full 33-word caller passed 144 cases. The other caller passed 24 cases around its actual call and reloads. Native SDK32 tests passed 288 cases at both -O0 and -O2 with UBSan and rejected eight mutations.

## Production verification

The only changed object hash was generated_49D30.c.o. Two relocation entries changed order within the reset. Their sites, types, symbols and all other bytes were unchanged. All 1,475 production objects matched the independent prediction. Both links reproduced the baseline ELF byte for byte. The production map, decompressed image and progress CSV were unchanged. Existing duplicate Make recipe warnings remain. Live gameplay was not tested.

All 5,919 linked functions match with no drift. The audit retained 132 assembly slots. The full US ROM matched 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,544 remaining guards cover 1,101 Game, 57 Init and one Debugger function.
