# Dual impact position scheduling

[submitDualImpactEffects](../../conker/src/game/generated_EC420.c#L503) (func_150C01DC) now emits 163 of 185 words directly. Moving the Z read after the two resource copies and the burst count delays it until just before the count range. The full position is still captured before the first call. Both effects use that snapshot even when the first helper changes the owner. The second call still reloads the owner bytes.

Compared with [Note 4484](4484-game-impact-schedule-20261227.md), 41 guarded offsets retired and three were added, reducing the count from 60 to 22. The regression check in `python3 -B scripts/verify-150c01dc-impact.py` requires offsets +0x80 through +0x288 to match directly and checks all 24 bindings and 740 linked bytes. The padder rejected an incorrect expected instruction at +0x4C and a stale LO16 target at +0x3C.

## Verification and limits

The private Note 2648 fixtures ran 128 cases per stream and 64 cases per stream across the two indirect caller windows. Native SDK32 checks ran 8,192 cases at each of -O0, -O2 and -O3 with UBSan. The late-snapshot negative control checks that each coordinate is assigned before the first call without requiring consecutive lines. All eight mutations were detected.

All 306 simulated access interruptions agreed on public memory and calls. The guarded and retail streams also agreed on complete state and trace. Raw execution differed in 279 intermediate comparisons including private state and trace, up from 144 before this change. Raw access order remains distinct. Final state matched in all completed cases. Helpers were modeled and gameplay was not tested.

The 10-function owner object, all 1,475 production object hashes, ELF, map, binary and progress CSV matched the previous build. Existing duplicate Make recipe warnings remain. The assembly audit retained 132 slots. The 67,108,864-byte US ROM matched byte for byte with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 87,892 remaining guard rows cover 1,019 Game, 57 Init and one Debugger function.
