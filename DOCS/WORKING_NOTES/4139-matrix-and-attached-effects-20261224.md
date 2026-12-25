# Fixed matrix reads and attached effect rendering

The unguarded count advanced to 4,407 of 5,919 (74.46%). The remaining 95,855 guard rows cover 1,512 C functions. At this denominator 33 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1515F008 | 14 | 0 | 6 | readFixedMatrixElement |
| func_15155CFC | 127 | 13 | 4 | drawAttachedActorEffect |
| func_1517A9A8 | 30 | 7 | 6 | setupCachedEffectVariant |

The matrix reader uses a byte offset to access the two halves of a signed 16.16 matrix entry. Multiplication by 65536 keeps negative high halves defined and emits the original shift. The four calls at extracted image offsets 0x18C434, 0x18C454, 0x18C474 and 0x18C494 use indices 0, 5, 10 and 14.

The attached effect callback has an aligned pointer at 0x230FB0. Declaring heading before the actor pointer and using the phase helper directly in the vertical translation restored the 104-byte frame's original spill and reload locations. States 1 and 3 submit the active frame matrix and draw with the depth buffer temporarily disabled.

The cache setup call at 0x1A796C receives a byte variant. Comparing the two 32-bit words as unsigned restores the retail instruction order without a volatile parameter. The cache is updated only after setup. The externally visible calling conventions stay unchanged.

Run python3 -B scripts/verify-matrix-and-attached-effects.py for 171 raw words, 20 relocations and 12 cases per image. Run python3 -B scripts/verify-native-matrix-and-attached-effects.py for 32-bit checks at O0, O2 and O3 with trapping undefined behavior checks. Both tests cover signed fixed point limits, all four effect states, both frame matrices, exact display-list words, and cache hits and misses. Helpers are modeled. Live rendering was not exercised.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
