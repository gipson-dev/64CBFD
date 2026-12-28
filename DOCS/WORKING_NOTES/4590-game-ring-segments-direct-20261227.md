# Game ring segment spawner direct match

[spawnRingSegments](../../conker/src/game/generated_1C2C60.c#L3361) (func_15198110) now emits all 280 instructions directly after literal binding. Moving the request, motion and per-emission locals into the branch that actually emits restored the midpoint and float load schedule. The phase update and record mark remain outside that branch. All 25 guards from [Note 3159](3159-game-ring-segment-spawn-match-20261216.md) were removed.

The previous manifest rejected the new compact text as expected. The only raw differences were the 25 formerly guarded offsets. All 68 other functions retained their bytes, extents and relocation records. The updated manifest preserves the existing literal values and binding rules. The bound function matches all 35 relocation sites and keeps its 384-byte frame.

## Verification

- Run `python3 -B -m unittest tools.tests.test_game_ring_segment_spawn` after building. The four tests check the live owner profile, 32 single-byte literal pool mutations, zero guard rows, bound code before padding, linked bytes and the US image. There were 240 guest cases both directly and through the tick dispatcher, plus 240 SDK32 cases at each of -O0 and -O2.
- Run `python3 -B scripts/verify-game-effect-ring.py` for the caller. The updater passed 604 guest cases, four alias cases, 76 caller cases, 312 fault prefixes and 604 SDK32 cases per profile. All ten negative controls were detected. No live gameplay claim is made.
- The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,053 guard rows remain across 936 Game, 56 Init and one Debugger function.
