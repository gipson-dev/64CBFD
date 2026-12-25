# Below-height effect callback

The unguarded count advanced to 4,432 of 5,919 (74.88%). The remaining 95,374 guard rows cover 1,487 C functions. At this denominator 8 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15189EBC | 69 | 7 | 4 | handleBelowHeightEffect |

The callback ABI and the captured table and payload lifetimes follow Note 2151. No direct C caller was found. Naming the promoted double roll and moving the selector declaration ahead of the pointers gives IDO the original 80-byte frame and position spill at offset 0x40. The vector still has three components. The RNG runs only below the threshold. The state reset takes place even if the effect is skipped.

Run python3 -B scripts/verify-below-height-callback.py for 1,536 cases per guest image covering every signed index, three height comparisons and adjacent float values around 0.8. The selector swaps the payload pointer to check that the callback resets the captured payload. Run python3 -B scripts/verify-native-below-height-callback.py for 368 cases each at O0, O2 and O3 against the existing reference harness. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
