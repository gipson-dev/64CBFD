# Random effect construction and midpoint motion

The unguarded count advanced to 4,505 of 5,919 (76.11%). The remaining 94,628 guard rows cover 1,414 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1514AD9C | 118 | 36 | 2 | createRandomizedEffectFromPosition |
| func_1514BF9C | 175 | 6 | 11 | integrateDampedActorMidpoint |

The constructor sequences its two resource fields together. The caller in game_77AD0.c passes the actor position, opacity 255 and group zero. The midpoint update scopes the velocity change vector after the damping loop. Both wrappers (func_1514C258 and func_1514C288) still integrate before their separate follow-up calls.

The split literal-pool check accepts the original pair or the verified compiler-only pair. Both passed the same 112-byte pool digest and all 36 owner checks. Eight negative controls rejected altered bodies, mixed revisions, a changed pool, a wrong relocation and an altered size. The unsplit manifest is unchanged.

scripts/verify-random-effect-and-midpoint.py checks 293 unpadded words and 42 relocations. Each image passed 256 constructor calls with modeled draws and submission, plus 240 midpoint vectors. scripts/verify-native-random-effect-and-midpoint.py passed at -O0, -O2 and -O3. The three midpoint tests also passed, including store order and wrapper dispatch. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
