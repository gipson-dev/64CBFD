# Height queries, linked positions, material markers and record audio

The unguarded count advanced to 4,467 of 5,919 (75.47%). The remaining 94,983 guard rows cover 1,452 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1511A410 | 33 | 0 | 13 | findMaterialMarkerPair |
| func_15045384 | 114 | 8 | 6 | findLowestContext3Height |
| func_1504554C | 114 | 8 | 6 | findHighestContext3Height |
| func_150E6FAC | 72 | 5 | 3 | sampleLinkedRecordPosition |
| func_150A23E4 | 55 | 1 | 9 | startRecordSound |

Both context 3 queries now declare the vertex pointer in the loop. The byte offset, strict candidate ordering, first tie and result publication remain intact. Tools a0bc08a7 replaces stale expectations for 15 guards in each query with retail slot and empty ledger checks. The highest query is called at image offset 0x74274. No aligned direct call or literal pointer to the lowest query was found in the scanned Game image, so it is exercised directly.

The two material callers at offsets 0xF2394 and 0x1479F0 need the first two records marked -3 before the -33 terminator. The linked position callback at 0x22D4EC scopes the last random offset after the first angle call. The sound starter called at 0xCDF98 and 0xCEEF8 initializes the extra mask only in the inactive branch.

Run python3 -B scripts/verify-height-queries-record-sound-and-material-markers.py for 388 raw words, 22 relocations and 3,508 cases per image. Run python3 -B scripts/verify-native-height-queries-record-sound-and-material-markers.py for the 31 existing query and position tests, native loop and lookup cases and 2,580 sound cases with seven mutation controls per optimization level at O0, O2 and O3. Helpers were modeled and live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
