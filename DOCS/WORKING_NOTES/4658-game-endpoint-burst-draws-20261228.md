# Endpoint impact burst draw scheduling - 2026-12-28

[emitEndpointImpactBurst](../../conker/src/game/generated_1F2730.c#L182) (func_151C577C) follows [Note 3912](3912-game-endpoint-impact-burst-20261223.md). This change removes 14 of 31 guards without adding or editing any remaining row. IDO produces 429 of 446 words directly with 51 relocation sites and the original 408-byte frame.

The flash scale and mist speed share one temporary with the later scale samples. The radial projection finishes using its radius before that temporary receives the angle draw. Separate integer draws keep their original call order, including the discarded advance before spray submission. The original constant references stay in place. A contiguous literal trial skipped a repeated 0.1f at D_800AAAD8 and would have shifted later addresses.

The remaining 17 rows cover the spray entry branch, the mist factor load, particle loop initialization and the packet flag registers.

## Verification

- Run python3 -B scripts/verify-game-endpoint-impact-burst.py to compare raw IDO, fitted relocations, all 14 recovered positions and the linked US slot. The actor-switch check initially failed to locate an ELF slot during the build. After the build, all four offsets resolved and the unchanged scripts/verify-actor-switches.py passed 488 words, 221 entries and 4,096 dispatches per profile.
- The private burst harness compared 384 retail, raw and fitted cases including 128 through the caller and all eight switch combinations. Native -O0, -O2 and -O3 reproduced the archived 735,668-byte trace and rejected flag and motion mutations. Helpers were simulated. No gameplay or hardware test.
- Seven neighbors and the entire fitted object were unchanged. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings persist. All 5,919 linked functions matched without drift and 132 retained assembly entries passed the audit. Complete 67,108,864-byte US ROM SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a verified.

82,361 guard rows remain across 955 routines (899 Game, 55 Init and one Debugger). The guard-free count remains 4,964.
