# Height effect dispatch slots 1, 4 and 5

The unguarded count advanced to 4,490 of 5,919 (75.86%). The remaining 94,810 guard rows cover 1,429 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151A9AA4 | 63 | 6 | 6 | probeHeightEffectSlot1 |
| func_151A9DC0 | 64 | 5 | 7 | probeHeightEffectSlot4 |
| func_151A9EC0 | 66 | 7 | 6 | probeHeightEffectSlot5 |

The three callbacks keep the captured actor pointer outside a block that owns both position and height. This recovers the compiler stack layout while preserving the live identity and category reads after a successful height query. Slot 1 submits kind 3 and slot 4 submits kind 2 with the same sound request. Slot 5 uses kind 2 with a different sound request and an extra actor update. Slot 4 omits the final actor call.

scripts/verify-height-effect-slots-1-4-5.py runs 360 cases per image through the ten-word dispatch window starting at 0x15158F40 with the actual table at 0x8008AFD0. It checks mask skips, two stack alignments, threshold boundaries, NaNs, signed hits, mutated positions, replaced actor pointers and callback order. scripts/verify-native-height-effect-slots-1-4-5.py checks 3,618 calls per optimization level at O0/O2/O3. Sound submissions use a test double. Gameplay and audible results were not assessed.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
