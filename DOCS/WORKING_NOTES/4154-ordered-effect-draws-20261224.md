# Ordered random draws for three effect routines

The unguarded count advanced to 4,436 of 5,919 (74.95%). The remaining 95,242 guard rows cover 1,483 C functions. At this denominator 4 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1514F808 | 60 | 3 | 17 | sampleRandomBasisPosition |
| func_15070F60 | 180 | 22 | 53 | emitSelectedActorEffects |
| func_1510558C | 175 | 36 | 57 | emitMapSurfaceBurst |

The three basis-position callers supply a basis, scale and writable vector. The two actor wrappers supply byte selectors zero and one. The expiry callback takes a map record with an emitter at offset 0x110. Notes 1983, 2979 and 2581 document their interfaces.

IDO emits the retail draw sequence from call arguments. C leaves argument evaluation order unspecified, so each native path keeps separate statements for the draws. The basis calculation retains the product grouping and the three sequential output writes. The actor reads its volatile selector twice before the burst draws. The map effect tests the live surface kind after the first submission.

Run python3 -B scripts/verify-ordered-effect-draws.py for 840 basis, 1,250 actor and 368 map cases per image. Run python3 -B scripts/verify-native-ordered-effect-draws.py for 362 basis, 1,243 actor and 180 map cases at each of O0, O2 and O3. Seven guest actor cases with out-of-range coordinate conversions stay outside native coverage. The harness models helpers and uses the three-float point type for the map fixture. Existing pointer diagnostics in separate functions remain. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
