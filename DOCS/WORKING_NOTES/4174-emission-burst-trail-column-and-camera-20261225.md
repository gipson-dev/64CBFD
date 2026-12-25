# Actor emissions, composite bursts, heading trails, columns and camera speed

The unguarded count advanced to 4,499 of 5,919 (76.01%). The remaining 94,673 guard rows cover 1,420 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_150B0348 | 177 | 26 | 53 | submitActorEmissionPair |
| func_150F85A0 | 171 | 12 | 3 | submitCompositeBurst |
| func_151945CC | 114 | 18 | 9 | submitSourceHeadingTrail |
| func_15013778 | 125 | 11 | 17 | spawnColumnEffect |
| func_150D1530 | 183 | 13 | 8 | updateSpeedCamera |

Each routine now scopes temporary values to the code that consumes them. The emission pair has a direct call at extracted image offset 0xAACB0. The composite burst, source heading trail, record column and speed camera have function pointers at offsets 0x22B1B8, 0x22B17C, 0x227978 and 0x22E180. The three source diagnostics pointed to unchanged lines outside these routines.

scripts/verify-emission-burst-trail-column-and-camera.py checks 2,578 cases per image across the five functions. scripts/verify-native-emission-burst-trail-column-and-camera.py exercises current bodies at O0/O2/O3 including 18,336 camera cases per profile and the record column through both its dispatcher and a direct caller. The emission fixture uses the historical symbol table and current retail global bytes. The composite burst test now checks all 171 raw words without a patch. The tests cover packet contents, failure paths, speed limits and both transitions of the camera flags. Gameplay and visual or audible outcomes were not assessed.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
