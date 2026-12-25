# Timer cleanup, descriptor tags, view projection and randomized effects

The unguarded count advanced to 4,358 of 5,919 (73.63%). The remaining 96,245 guard rows cover 1,561 C functions. At this denominator 82 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15155EF8 | 17 | 3 | 7 | releaseKeyedTimerRecord |
| func_150174C0 | 46 | 8 | 13 | adjustTagTwoDescriptorEntries |
| func_15012370 | 64 | 9 | 16 | rebuildViewProjectionMatrices |
| func_151C5588 | 71 | 18 | 3 | spawnRandomizedEffect |

The timer cleanup releases an optional child before releasing the record. The descriptor and projection loops index the live tables directly through local macros. Introducing a row pointer or a view pointer changed the compiled objects. The projection table retains its 32-bit N64 address representation. The effect routine preserves the input position while drawing the scale and angle values.

The descriptive names in `conker/include/cbfd_function_names.h` are inferred from the code. Retail builds retain address symbols. Run `python3 -B scripts/verify-timer-tags-projection-effect.py` for 198 raw words, 38 relocations and eight guest cases per image. Cases cover the cleanup call sequence, empty and populated tag tables, zero through two views and effect parameters. External helpers are modeled.

Run `python3 -B scripts/verify-native-timer-tags-projection-effect.py` for 32-bit native tests at O0, O2 and O3 with trapping undefined behavior checks.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
