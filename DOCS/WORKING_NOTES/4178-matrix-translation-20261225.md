# Matrix translation without scheduling guards

The unguarded count advanced to 4,508 of 5,919 (76.16%). The remaining 94,589 guard rows cover 1,411 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15142314 | 49 | 2 | 34 | readMatrixTranslation |

The scale constant now lives only inside the fixed-point branch. This preserves the signed high and low halfwords, unsigned 64-byte index arithmetic and sequential output stores. The zero flag still copies float components directly. The signature remains consistent with callers in generated_118400.c and generated_173D40.c and the linked image retains all 16 direct calls.

scripts/verify-matrix-translation.py checked the 49 raw words and two flag relocations, then ran 4,096 cases per image. The cases include every nonzero mode byte, wrapped indices, special float encodings and overlapping destinations. scripts/verify-native-matrix-translation.py used the existing independent reference with the installed function for 66,816 cases at each of -O0, -O2 and -O3. The owner compiler still warns about unrelated pointer types. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
