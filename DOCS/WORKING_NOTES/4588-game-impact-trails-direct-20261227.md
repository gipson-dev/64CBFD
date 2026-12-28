# Game impact burst and trails direct match

[emitImpactBurstAndTrails](../../conker/src/game/generated_DDB60.c#L75) (func_150B06B0) now emits all 236 instructions directly from IDO. The 27 guards in [Note 4490](4490-game-impact-trail-schedule-20261227.md) were removed. The trail and angle array are local to the ordinary impact path after the burst. The request is cleared after both values are set, and each selector is assigned immediately before its submission. The raised impact path is unchanged.

## Verification

- Run `python3 -B scripts/verify-150c01dc-impact.py` after building. It requires zero guards and verifies all 47 relocations, 944 linked bytes, and the eight-word caller window containing the call at 0x15194E90 and its delay slot.
- Run `python3 -B -m unittest tools.tests.test_game_impact_effect`. Both tests passed. Private guest replay of the compact and production objects passed 128 cases each, covering all 236 instructions. Native SDK32 checks passed 128 cases per profile at -O0, -O2 and -O3 and detected all six negative controls. Helpers were modeled. No live gameplay claim is made.
- The frame remains 320 bytes. All five other functions retained their raw bytes and relocations. The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,111 guard rows remain across 938 Game, 56 Init and one Debugger function.
