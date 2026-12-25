# Sound transitions, resource cleanup, texture frames and player commands

The unguarded count advanced to 4,370 of 5,919 (73.83%). The remaining 96,105 guard rows cover 1,549 C functions. At this denominator 70 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1509D054 | 14 | 5 | 4 | releaseResourceRowTable |
| func_15127520 | 164 | 9 | 4 | updateCameraSoundTransition |
| func_15095060 | 29 | 4 | 30 | selectTextureFrameDescriptor |
| func_100100E0 | 29 | 4 | 20 | retargetMatchingActorSounds |
| func_1506D6B4 | 38 | 7 | 6 | dispatchFloorHealthCommand |

The cleanup routine reads the resource table inside the non-null branch. The camera callback indexes the selected sound row directly during transitions. The texture routine writes the shared descriptor and optionally attaches it to an owner. The Init sound scan keeps a fixed upper bound and replaces all three identifiers on matching rows. The player routine selects an eight-bit command from the health threshold and preserves the low halfword.

The names in `conker/include/cbfd_function_names.h` are inferred from the code. Retail builds retain address symbols. Run `python3 -B scripts/verify-sound-texture-command.py` for 274 raw words, 29 relocations and 15 guest cases per image. Tests cover repeated cleanup, camera mode and sound changes, both texture addressing modes, empty and populated sound lists, and player command thresholds. External helpers are modeled.

Run `python3 -B scripts/verify-native-sound-texture-command.py` for 32-bit native tests at O0, O2 and O3 with trapping undefined behavior checks.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
