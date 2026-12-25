# Sequence heading in degrees

The unguarded count advanced to 4,422 of 5,919 (74.71%). The remaining 95,644 guard rows cover 1,497 C functions. At this denominator 18 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1501FE68 | 96 | 13 | 8 | writeSequenceHeadingDegrees |

func_1501EC38 passes the selected sequence percentage and the address of TRACK[4]. With fewer than two keys the destination stays untouched. Otherwise the routine clamps the percentage, samples the sequence and chooses either the sample pair or the middle two points of the key window. It converts the X/Z angle to degrees.

Only local declaration order changed. The 136-byte frame now places the matrix at sp + 0x30, the frame index at sp + 0x60 and the sample points at sp + 0x6C. IDO emits all 96 words and 13 relocations directly.

Run python3 -B scripts/verify-sequence-heading-degrees.py for raw compiler checks and 40 guest cases per image. Run python3 -B scripts/verify-native-sequence-heading-degrees.py for 40 cases at each of O0, O2 and O3. The tests model the sampling, window and angle helpers and check both group and index selection, clamping, direction, call order and adjacent output words. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
