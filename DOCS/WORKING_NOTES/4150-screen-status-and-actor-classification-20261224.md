# Active screen status text and actor effect classification

The unguarded count advanced to 4,429 of 5,919 (74.83%). The remaining 95,402 guard rows cover 1,490 C functions. At this denominator 11 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151E84B0 | 92 | 27 | 2 | drawActiveScreenAndStatusText |
| func_151592B8 | 46 | 2 | 9 | classifyActorEffectState |

The display routine called from game_45B80.c now threads the commands argument through setup and the optional screen callback. Removing the old result pointer and stack padding preserves the 32-byte frame. The status path chooses between two text pairs and checks the frame every two or sixteen ticks.

The owner effect code in generated_185560.c calls func_151592B8 with the owner and classification byte. The routine checks the two special type codes before falling back to flag and motion tests. Sharing the comparison and result variable puts the two-byte lookup at sp + 0x0C. The existing integer cursor assumes 32-bit pointers.

Tools commit b925b5ac pins the new raw classifier and complete renderer object. Of the 37 functions, only the nine guarded words in the classifier changed before padding. Both verified variants passed. Independent mutations to the classifier, a different renderer and the literal pool each failed. The 22 literal reference sites are unchanged.

Run python3 -B scripts/verify-screen-status-and-actor-classification.py for raw compiler checks and 392 cases on each guest image. Run python3 -B scripts/verify-native-screen-status-and-actor-classification.py for the same 72 classification cases and 320 display cases at O0, O2 and O3. The tests model external screen and drawing helpers. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
