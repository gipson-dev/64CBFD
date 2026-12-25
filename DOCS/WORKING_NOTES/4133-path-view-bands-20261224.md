# Wrapped path conditions, projection offsets and event bands

The unguarded count advanced to 4,389 of 5,919 (74.15%). The remaining 95,996 guard rows cover 1,530 C functions. At this denominator 51 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15075938 | 70 | 13 | 3 | testWrappedPathCondition |
| func_1510B958 | 30 | 6 | 5 | updateProjectionViewOffsets |
| func_150C2424 | 62 | 8 | 4 | emitEvent2EEffectBands |

The path check takes the address of the count table pointer on the negative wrap branch. It compares the signed offset with a target or the last usable path index. The projection update reads the selected 0x180-byte view through the address of its base pointer. The first effect band shares one X coordinate while its Z endpoints are -328 and 328. The second band holds both Z endpoints at -580.

The aliases in conker/include/cbfd_function_names.h describe observed behavior. Retail symbols are unchanged. game_45B80 calls the projection update and generated_50D80 calls the effect routine. No direct C caller was found for the script condition. Its void signature remains intact.

Run python3 -B scripts/verify-path-view-bands.py for 162 raw words, 27 relocations and 11 guest cases per image. Tests cover both wrap directions, all four comparisons, the sentinel target, two view indices and both sets of effect arguments. External helpers are modeled. Run python3 -B scripts/verify-native-path-view-bands.py for 32-bit checks at O0, O2 and O3 with trapping undefined behavior checks.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
