# Actor sounds, motion, resource ranges and drawing

The unguarded count advanced to 4,365 of 5,919 (73.75%). The remaining 96,169 guard rows cover 1,554 C functions. At this denominator 75 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1000FD38 | 47 | 7 | 6 | stopMatchingActorSounds |
| func_150356C8 | 19 | 4 | 9 | reserveProjectionDrawRecord |
| func_1503F964 | 34 | 6 | 14 | selectNextFlaggedActor |
| func_151D8718 | 19 | 4 | 3 | integrateVerticalMotion |
| func_1517D690 | 72 | 11 | 20 | drawQueuedPositions |
| func_15003668 | 142 | 49 | 20 | collectObjectResourceRanges |
| func_151770C8 | 101 | 18 | 4 | drawParticleForView |

Direct table reads restore the sound state update, projection allocation, actor selection, queue access and resource start offset. The vertical update saves the initial velocity for displacement. The particle renderer assigns the packet inside gSPDisplayList. The SDK macro evaluates that argument once. Passing commands++ alone changed the compiled object. The actor selector has one trailing alignment word.

The names in `conker/include/cbfd_function_names.h` are inferred from the code. Retail builds retain address symbols. Run `python3 -B scripts/verify-audio-motion-resource-draw.py` for 434 raw words, 99 relocations and 14 guest cases per image. Tests cover sound matching, allocation limits, actor wraparound, vertical displacement, reverse queue order, skipped resource records and the final display-list command. External helpers are modeled.

Run `python3 -B scripts/verify-native-audio-motion-resource-draw.py` for 32-bit native tests at O0, O2 and O3 with trapping undefined behavior checks.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
