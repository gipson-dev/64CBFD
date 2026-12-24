# Eight direct Game and Init matches with descriptive native names

The unguarded count advanced to 4,344 of 5,919 (73.39%). The remaining 96,407 guard rows cover 1,575 C functions. At this denominator 96 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1000EE70 | 52 | 1 | 18 | audioUpdateActorSoundPosition |
| func_15195D00 | 53 | 10 | 4 | appendDisplayListTileRecord |
| func_15155780 | 31 | 2 | 8 | createKeyedTimerRecord |
| func_1507266C | 53 | 13 | 4 | initializeCarriedActor |
| func_1503F62C | 99 | 9 | 24 | allocateAttachedRecordBuffers |
| func_150C3574 | 264 | 40 | 11 | updateState24ActorMotion |
| func_15154C90 | 60 | 5 | 7 | updateTimedEffectOpacity |
| func_15179FE0 | 131 | 9 | 16 | spawnSpinningPiece |

Include `conker/include/cbfd_function_names.h` before the definitions and callers in a native build to give these routines descriptive C symbols. These are inferred names. The header also names the eight routines from Notes 4120 and 4121. Their native fixtures passed again with the header included. Retail builds keep the existing linker symbols.

The list insertion changes four instructions in the compact object. All 68 neighboring functions and their relocations remain unchanged. The updated owner manifest pins both the source and compact code hashes.

Run `python3 -B scripts/verify-named-game-init.py` for 743 raw words, 89 relocations and 15 guest calls per image. Run `python3 -B scripts/verify-native-names.py` for the named 32-bit C routines at O0, O2 and O3 with trapping undefined behavior checks. External calls are modeled. The attachment test covers initial allocation failure.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
