# Paired surface trace and associated actor update

The unguarded count advanced to 4,462 of 5,919 (75.38%). The remaining 95,020 guard rows cover 1,457 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151C71A0 | 243 | 9 | 4 | tracePairedSurfaceHits |
| func_1511473C | 91 | 11 | 33 | updateAssociatedActor |

The callback at 0x80082EC0 tests opposite directions from the midpoint. Combining the three flag assignments alone matched the callback but changed func_151C7E98 in the same object. Scoping these flags to the double hit retained all neighbors. Tools commit b74b64e4 compares raw IDO output and relocation bindings directly with the production object. The linked trace test checks both directions and all 24 outgoing arguments.

The associated actor update in generated_13D350 now exits early for a null actor or an index at or above the signed limit. It reads the running halfword after func_15114348, updates it and copies its stored low half on an association match. The caller supplies a 0x32C actor slot and record index.

Run python3 -B scripts/verify-paired-trace-and-actor-update.py for 334 raw words, 20 relocations, 2,592 actor cases per image and 1,280 linked trace cases. Run python3 -B scripts/verify-native-paired-trace-and-actor-update.py for 2,592 actor cases and 1,280 trace cases at each of O0, O2 and O3. The tests model helper behavior. No live gameplay was tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
