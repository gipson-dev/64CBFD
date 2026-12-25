# Record value and actor interaction request

The unguarded count advanced to 4,544 of 5,919 (76.77%). The remaining 94,062 guard rows cover 1,375 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15088218 | 22 | 2 | 9 | getRecordValueInSixteenths |
| func_150597FC | 115 | 11 | 6 | requestActorInteraction |

Case 10 in func_1509E3DC passes args[2] to getRecordValueInSixteenths (ROM 0xCB9A0). Compute the record address before loading the signed whole units. Multiplication by 16 handles negative whole units and the unsigned addition preserves wraparound after truncating the float contribution. The two calls to requestActorInteraction at ROM 0x7FB94 and 0xDF004 pass an actor. Read the count directly and write the tag before clearing velocity and attachment state.

scripts/verify-record-value-and-actor-interaction.py checks 106 value cases and 2,288 request cases on each image. It models func_1505959C and verifies the selected slot and three writes at dispatch. scripts/verify-native-record-value-and-actor-interaction.py repeats those cases at -O0, -O2 and -O3. These checks cover the request through dispatch, leaving downstream gameplay untested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
