# Resource dependency checks, record reset and bounded display lists

The unguarded count advanced to 4,354 of 5,919 (73.56%). The remaining 96,284 guard rows cover 1,565 C functions. At this denominator 86 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1509D08C | 61 | 4 | 12 | checkResourceRowDependencies |
| func_15133A50 | 17 | 0 | 9 | resetRecordWithOffset |
| func_151E8620 | 49 | 20 | 14 | dispatchBoundedDisplayList |

The dependency check indexes the bitset directly and uses 32-bit unsigned address arithmetic before testing the table pointer. This is the N64 address model. A 64-bit host port must preserve pointer width. Moving the calculation below the null check changed the raw IDO output. The record reset stores the offset value before clearing six fields. The display-list routine reads the live mode after its callback and restores the original cursor when the result exceeds the buffer limit.

The descriptive names in `conker/include/cbfd_function_names.h` are inferred from the code. Retail builds retain address symbols. Run `python3 -B scripts/verify-resource-record-display.py` for 127 raw words, 24 relocations and 13 guest cases per image. These cover missing tables and records, optional outputs, dependency bits, reset bounds, callback mode changes and cursor overflow. The callback is modeled.

Run `python3 -B scripts/verify-native-resource-record-display.py` for 32-bit native tests at O0, O2 and O3 with trapping undefined behavior checks.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
