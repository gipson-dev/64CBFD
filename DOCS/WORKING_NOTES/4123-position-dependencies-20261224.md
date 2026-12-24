# Position queue, script dependency bits and owner ID checks

The unguarded count advanced to 4,347 of 5,919 (73.44%). The remaining 96,369 guard rows cover 1,572 C functions. At this denominator 93 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1517D578 | 33 | 4 | 29 | enqueuePositionRecord |
| func_1509C120 | 66 | 12 | 7 | refreshScriptDependencyBits |
| func_1519C910 | 14 | 0 | 2 | matchesEitherOwnerId |

The queue widens its byte count to a signed halfword and publishes the count after filling the entry. The dependency routine retains the final candidate allocation directly from its four-slot array. The ID check reads the unsigned halfword at object offset 0x84 for each comparison. Only two instructions changed in that compact object. All 68 neighboring functions and their relocations are unchanged.

The opt-in native names are in `conker/include/cbfd_function_names.h`. Retail symbols remain stable. Run `python3 -B scripts/verify-position-dependencies.py` to check 113 raw words, 16 relocations and 21 guest cases per image. This includes queue saturation, unsigned owner comparisons, all four allocation counts, release order and the 27-byte copy. The helpers are modeled.

Run `python3 -B scripts/verify-native-position-dependencies.py` for the named 32-bit C routines at O0, O2 and O3 with trapping undefined behavior checks.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
