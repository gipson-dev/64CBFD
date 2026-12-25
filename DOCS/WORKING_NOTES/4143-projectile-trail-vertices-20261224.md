# View-facing projectile trail vertices

The unguarded count advanced to 4,413 of 5,919 (74.56%). The remaining 95,816 guard rows cover 1,506 C functions. At this denominator 27 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151C2AD0 | 223 | 4 | 5 | buildProjectileTrailVertices |

Slot 20 in the table used by func_1513DB00 dispatches this callback. It produces a quad from the projectile position and smoothed motion vector. The cross product with the camera ray determines the width direction. An end-on view or stationary projectile produces a zero-width strip. Alpha fades to zero at the trailing pair.

The isolated match in Note 4142 depended on the surrounding code. Calculating the motion base before the camera lookup in the original location yielded 872 bytes. Moving declarations alone did not recover the original code. Placing the definition after func_151C2F48 with the earlier motion base calculation reproduced all 892 bytes, the 176-byte frame and all four call relocations. The final object retains its original function addresses. The precise internal cause of IDO's ordering sensitivity is unknown.

Run python3 -B scripts/verify-projectile-trail-vertices.py for the raw compiler comparison and 600 guest cases per image through the actual slot-20 dispatch. Only the heap allocator is modeled. Tests cover four views, both buffer halves, allocation failure, fresh and reused storage, positive and negative widths, a collapsed segment, the end-on case, endpoint alpha and surrounding bytes. Run python3 -B scripts/verify-native-projectile-trail-vertices.py for 336 cases at each of O0, O2 and O3 with modeled buffer and camera helpers. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
