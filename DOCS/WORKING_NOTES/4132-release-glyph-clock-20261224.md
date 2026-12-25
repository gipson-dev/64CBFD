# Resource cleanup, command glyphs, class transitions and clock chimes

The unguarded count advanced to 4,386 of 5,919 (74.10%). The remaining 96,008 guard rows cover 1,533 C functions. At this denominator 54 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15030158 | 102 | 17 | 5 | unlinkAndReleaseResourceNode |
| func_15080BE8 | 31 | 20 | 4 | releaseCommandTextBuffers |
| func_15041508 | 54 | 0 | 11 | drawCommandGlyph |
| func_15178EFC | 67 | 23 | 6 | setSlotDisplayState |
| func_15158D2C | 158 | 11 | 10 | dispatchOwnerClassTransitions |
| func_1510AA44 | 229 | 5 | 10 | advanceClockHandsAndChimes |

Three cleanup paths now name the allocation being released. The text routine explicitly converts stored 32-bit addresses to pointers. The glyph renderer stages the horizontal texture coordinate. The transition dispatcher saves the previous first class in a halfword and stages the active mask. The clock compares the previous quarter first and stores hand angles in retail order.

Tools commit 56beb091 pins the direct dispatcher body and complete owner text. The check passed all 37 functions and 22 literal relocations. Separate one-byte changes to the dispatcher, renderer and literal pool were each rejected.

The inferred aliases in conker/include/cbfd_function_names.h preserve retail symbols. Node and glyph callers are in the same files. Text cleanup is called in generated_90840. Slot state callers include generated_50D80 and init_B1B0. The latter declares an unused s32 result for the void routine. This existing mismatch is unchanged. No direct C callers were found for the clock or transition dispatcher.

Run python3 -B scripts/verify-release-glyph-clock.py for 641 raw words, 76 relocations and 17 guest cases per image. Cases cover immediate and delayed releases, list links, glyph row boundaries, the 300-slot cleanup, class filtering and clock rollover. External helpers are modeled. Run python3 -B scripts/verify-native-release-glyph-clock.py for 32-bit checks at O0, O2 and O3 with trapping undefined behavior checks.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
