# Phase and scale model constructor

The unguarded count advanced to 4,521 of 5,919 (76.38%). The remaining 94,393 guard rows cover 1,398 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151B6010 | 145 | 4 | 24 | createPhaseScaleModel |

func_1513783C selects func_151B6010 or func_151B5BF0 through SurfaceModelFactory. In the non-sentinel duration branch, calculate the step and duration before setting flags to 0x3980. These fields are independent and no pointer to the descriptor escapes before both are written. The 176-byte frame and all 14 argument lanes remain intact.

scripts/verify-phase-scale-model.py checks 1,372 guest cases per image, covering 141 of 145 body words and every word of the forwarding wrapper and memcpy. The compiler comparison covers all 145 words. scripts/verify-native-phase-scale-model.py executes the installed source and wrapper in separate SDK32 units with strict aliasing, LTO and UBSan across 1,312 cases each at -O0, -O2 and -O3. The core factory is modeled. No live gameplay test was performed.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
