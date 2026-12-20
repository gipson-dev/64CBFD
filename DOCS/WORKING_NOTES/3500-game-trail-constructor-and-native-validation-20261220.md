# Trail constructor and native validation

2026-12-20 ? Tools `fce09002` ? Follow-up to [3499](3499-game-trail-update-study-20261220.md)

## Interpolation inputs

The Game instruction scan found four direct calls to `func_151994B8`. The test executes each caller from its entry through the constructor's 340-byte profile copy. It supplies an actor and simulates the transform and allocation helpers. It checks that request bytes 88?155 survive at profile offsets 76?143. The interpolation fraction moves from request +0x90 to profile +0x84.

| Caller | Call site | Capacity | Length limit | Fraction (rounded) |
| --- | --- | ---: | ---: | ---: |
| func_1506F1A8 | 0x1506F50C | 15 | 1,200 | 0.392 |
| func_1506F54C | 0x1506F8A8 | 15 | 370 | 0.369 |
| func_15070898 | 0x15070C00 | 15 | 312 | 0.307 |
| func_1519C9C4 | 0x1519CD30 | 15 | 703 | 0.436 |

The dispatcher test adds 192 cases with these profile bytes and synthetic point histories to the existing 320 cases. All four profiles emitted children with both history sources. For each emission the independent single-precision sum of the surviving segment lengths reached the target before the scan ran out of points. These results cover the sampled histories. They do not prove that later mutations or extreme floating-point inputs cannot cause a miss.

## Repeatable validation

Run the following tests in order from the repository root with `python -B -m unittest` and the indicated test name. Use WSL for IDO and GCC and an environment with Unicorn for the dispatcher.

1. `tools.tests.test_game_trail_update_1519a9a4_study.TrailUpdateStudy.test_owner`
2. `tools.tests.test_game_trail_update_1519a9a4_study.TrailUpdateStudy.test_z_dispatch`
3. `tools.tests.test_game_trail_native_1519a9a4_study.TrailNativeStudy.test_native`

The second step writes an ignored 1,094,252-byte fixture stream from the retail runs. Both producer and consumer check its SHA-256. The native test converts mixed-width fields individually and checks the ordered helper arguments, child requests, 44-byte motion copies, return value, actor, profile and point buffers. The vector length and texture wrap helpers replay recorded results. External services remain simulated.

The candidate passed all 512 paired MIPS cases and all 512 native fixtures at each of -O0, -O2 and -O3. Six changes to trace height, clipping, texture scrolling, child kind, gravity and owner arguments were rejected.

The 709-word candidate remains outside production. The next comparison should cover the clipping, unsigned opacity conversion and emission paths before considering any guards. No matching credit or host-port changes.
