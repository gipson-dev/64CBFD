# Audio stream DMA reader

The unguarded count advanced to 4,511 of 5,919 (76.21%). The remaining 94,529 guard rows cover 1,408 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151F3C4C | 75 | 22 | 11 | readAudioStreamViaDma |

The stream reader compares the requested end position with the stream extent in retail operand order. The shared prototype now agrees with the four-argument definition and its signed byte-count return. func_15016170 registers the reader through func_151F3C34, which writes D_800E0DFC. The setup is indirect. The production build recompiled both game_43620.c and libultra/audio/game_21FC90.c.

scripts/verify-audio-stream-dma.py checks all 75 instructions and 22 relocations. Each image passed 1,360 cases with modeled DMA, cache invalidation and copy services. They cover explicit seeks, continuation, length clipping, failed transfers, zero lengths and changes to the cursor during copying. scripts/verify-native-audio-stream-dma.py exercised the same cases against the installed source and SDK synth layout at -O0, -O2 and -O3. The existing allocation warning at line 78 of game_21FC90.c remains outside the change. Hardware DMA timing and live audio playback were not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
