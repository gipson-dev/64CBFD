# Callback, resource, view, effect and display loops

The unguarded count advanced to 4,455 of 5,919 (75.27%). The remaining 95,096 guard rows cover 1,464 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1516706C | 21 | 4 | 2 | runRegisteredCallbacks |
| func_150B6D78 | 33 | 10 | 2 | releaseResourceSlots |
| func_150A104C | 94 | 3 | 20 | applyViewRecords |
| func_151A6BD8 | 46 | 4 | 10 | findEffectBySource |
| func_151EADFC | 156 | 6 | 2 | drawDecimalValue |

The callback and release loops pair their cursor and end assignments in one expression. The first visits three callback slots and observes replacements made by prior calls. The second releases the leading resource and ten slots, then sets state 3. The view query skips null records before calling func_150A1DA0 and reloads the current record afterwards. Effect lookup advances through both selected columns in row order. The display routine scales both coordinates together before drawing significant digits.

The direct callers are in game_45B80, generated_E4070, generated_CDE80, generated_1D2B10 and generated_215960 respectively. Run python3 -B scripts/verify-callback-resource-view-effect-and-display-loops.py for 350 words and 27 relocations, 2,320 loop and lookup cases, 1,027 views and 324 decimal displays per image. The decimal suite also checks both caller windows and native packets. Run python3 -B scripts/verify-native-callback-resource-view-effect-and-display-loops.py for all 2,048 resource masks, callback replacement, effect order and 256 view combinations at O0, O2 and O3. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
