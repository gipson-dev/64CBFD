# Lowest triangle, actor timer and oriented quads

The unguarded count advanced to 4,519 of 5,919 (76.35%). The remaining 94,432 guard rows cover 1,400 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15044ED0 | 127 | 12 | 16 | findLowestTriangleAbovePoint |
| func_1502FD70 | 39 | 8 | 17 | updateActorSlotTimer |
| func_15165F80 | 102 | 6 | 15 | createOrientedQuadPair |

The height query declares the vertex cursor inside the three-vertex copy and indexes metadata in a separate block. Two direct callers use this query. It selects the first lowest triangle at or above the point and copies it before the final threshold test.

The timer has two direct calls and checks the mode 0x1D override before testing either sentinel. It compares the unscaled byte directly with 0xFF. A null object or zero duration stores three. For a positive duration it compares the full product against the old timer before assigning the low byte. The nine-argument quad factory has seven direct calls. Separate cursors keep the flat geometry pass independent from texture-coordinate initialization.

scripts/verify-triangle-timer-and-oriented-quads.py checked 268 raw instructions and 26 relocations. Each image passed 450 height queries, 7,196 timer cases and 768 quad cases. scripts/verify-native-triangle-timer-and-oriented-quads.py passed 450 queries, 263,168 timer combinations and 4,096 quad cases per optimization level at -O0, -O2 and -O3. All 12 quad negative controls were effective. The tests model external services. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
