# Resource hit scan, plane contact and tagged effect

The unguarded count advanced to 4,516 of 5,919 (76.30%). The remaining 94,480 guard rows cover 1,403 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151BECB8 | 119 | 12 | 7 | scanActorsForResourceHits |
| func_151319C4 | 78 | 8 | 8 | dispatchRecordPlaneContact |
| func_15011D60 | 109 | 10 | 14 | createTaggedResourceEffect |

The resource hit scan keeps mode and effect position inside the scan block. It records the hit after the first notification, with the same observable callback order. Its address appears at ROM offset 0x22F854. The plane callback constructs its three coordinates in order inside the successful height query. Three direct wrappers supply the response from the record at offsets 0xA8 or 0xB0. The tagged constructor isolates the effect pointer from resource lookup and retains the legacy byte-count argument. The callback table entry is at ROM offset 0x227A24.

scripts/verify-resource-scan-contact-and-tagged-effect.py verified all 306 compiler words and 30 relocations. Each image passed 1,584 scan cases, 2,100 contact cases and 1,394 direct or dispatched tagged calls. The scan's installed test verifies the ROM against the checked-in hash, identical to the private baseline. scripts/verify-native-resource-scan-contact-and-tagged-effect.py passed 6,528 scan, 4,020 contact and 1,515 tagged executions with 26 effective negative controls. Native tagged tests use indices 0 through 7. The guest also covers wider mapped inputs. Live gameplay was not tested.

The existing pointer/integer warnings in generated_1E73B0.c concern unrelated calls to func_151BFB2C.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
