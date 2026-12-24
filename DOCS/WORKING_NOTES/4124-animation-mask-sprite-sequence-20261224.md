# Animation frame, paired masks, seed sprite and sequence search

The unguarded count advanced to 4,351 of 5,919 (73.51%). The remaining 96,319 guard rows cover 1,568 C functions. At this denominator 89 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1507C324 | 19 | 0 | 8 | copyClampedAnimationFrame |
| func_1503EF4C | 30 | 6 | 2 | testPairedMaskRequirements |
| func_15193390 | 73 | 6 | 22 | initializeSeedSprite |
| func_15023BB0 | 140 | 6 | 18 | findNextFilteredSequenceEvent |

The frame copy retains the volatile destination and reads the frame limit directly. The mask routine tests both table entries in place. The sprite constructor selects the explicit height first and falls back to the lowered position on a sentinel. The event search uses the sequence table directly and initializes time before the count.

The opt-in native names are in `conker/include/cbfd_function_names.h`. Retail symbols remain stable. Run `python3 -B scripts/verify-animation-mask-sprite-sequence.py` to check 262 raw words, 18 relocations and 19 guest cases per image. Cases include missing state pointers, clamping, all nine mask combinations, both height paths, signed filters and the previous event boundary. The sprite helpers are modeled.

Run `python3 -B scripts/verify-native-animation-mask-sprite-sequence.py` for the named 32-bit C routines at O0, O2 and O3 with trapping undefined behavior checks.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
