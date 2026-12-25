# Height effect dispatch slots 0, 6 and 7

The unguarded count advanced to 4,476 of 5,919 (75.62%). The remaining 94,910 guard rows cover 1,443 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151A99D0 | 53 | 4 | 6 | probeHeightEffectKind3 |
| func_151A9FC8 | 53 | 4 | 6 | probeHeightEffectKind4Slot6 |
| func_151AA09C | 53 | 4 | 6 | probeHeightEffectKind4Slot7 |

Each probe captures the actor pointer before opening a scope for the three-coordinate array. This gives IDO the original stack layout without changing the probe depth or when owner metadata is read. The table at 0x8008AFD0 dispatches slot 0 to kind 3 and slots 6 and 7 to kind 4. Each routine retains its own threshold symbol.

scripts/verify-height-effect-dispatch-slots.py checks 2,592 direct calls and 96 masked dispatch cases per image. Cases include threshold equality, NaNs, infinities, callback changes to position and owner metadata, and both stack phases. The caller check covers the ten-word window at 0x15158F40. scripts/verify-native-height-effect-dispatch-slots.py compiles each current body with its existing native harness at O0/O2/O3 and requires six negative controls per routine. Gameplay was not exercised.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
