# Position and scale overlap callback

The unguarded count advanced to 4,536 of 5,919 (76.63%). The remaining 94,203 guard rows cover 1,383 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15044CE4 | 23 | 1 | 7 | updatePositionAndTestOverlap |

The explicit signed result described in [Note 758](758-game-position-scale-overlap-wrapper-return-20261002.md) is retained. That note described a direct match, but the current pre-change CSV had seven guards for this slot. Reading record->scale[0] directly after the three sequential coordinate stores recovers the original register allocation and the 24-byte frame. The loaded scale is divided by 32 with truncation toward zero and copied to all three extents before func_15044B78 runs.

scripts/verify-position-scale-overlap.py checks the retail pointer at ROM 0x22A944 and runs 416 direct and list-dispatch cases per image. func_15044A28 calls D_80085E80[1] and uses its signed result to select secondary dispatch. The tests model the overlap and secondary services and exercise overlapping inputs. scripts/verify-native-position-scale-overlap.py runs all 22 oriented overlap tests including the real predicate, then tests all 65,536 signed halfword scales at -O0, -O2 and -O3. The record macro in the isolated fixture now follows the function definition so it cannot rewrite the parameter. No live gameplay claim.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
