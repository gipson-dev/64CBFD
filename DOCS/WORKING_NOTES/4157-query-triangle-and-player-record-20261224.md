# 75% of converted functions compile without retail word guards

The unguarded count advanced to 4,440 of 5,919 (75.01%). The remaining 95,212 guard rows cover 1,479 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1504452C | 75 | 0 | 20 | transformQueryTriangle |
| func_1508B194 | 16 | 4 | 5 | readPlayerRecordHalfword |

The previous published master commit cfe75875 had 4,415 guard-free functions. This series removes 503 guard rows from 25 functions. All 25 have distinct descriptive native names in conker/include/cbfd_function_names.h. The linked retail symbols stay unchanged. The threshold is the ceiling of three quarters of 5,919, or 4,440. The count excludes all 132 assembly slots. The remaining 1,479 guarded C functions still need 95,212 manifest rows.

Both final owners require the assembly preprocessor before IDO. Reading the signed vertex components in XYZ order restores the original scheduling for the three-point transform from Note 786. No aligned literal pointer or direct JAL to that transform was found in the extracted image. Command 17 of func_1509E3DC passes args[2] to the signed player-record accessor. Computing the byte offset before adding the base preserves the upper-bound-only check and the 12-byte stride. Negative indices remain caller-controlled.

Run python3 -B scripts/verify-query-triangle-and-player-record.py for 12 transforms, 128 direct reads and 128 command dispatches per image. Run python3 -B scripts/verify-native-query-triangle-and-player-record.py for 12 transforms and 2,080 reads at each of O0, O2 and O3. Tests include signed limits, offset signs, guard values around the output and a null base for rejected native indices. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
