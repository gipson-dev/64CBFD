# Actor image rendering, sine particle streams and ride control

The unguarded count advanced to 4,473 of 5,919 (75.57%). The remaining 94,928 guard rows cover 1,446 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15184FA4 | 300 | 27 | 3 | renderActorImage64 |
| func_151C4820 | 164 | 11 | 7 | emitSineParticleStream |
| func_150BDB70 | 199 | 20 | 12 | updateRideController |

The renderer called at 0x15186C88 groups the final pipe sync cursor increment and stores in one comma expression. The sine stream referenced at extracted image offset 0x22f054 declares the first sine in the emission loop. The ride routine referenced at extracted image offset 0x22ab64 gives the controller a local scope within the assigned-player branch. Flattening that scope produced two differing words in the trial. The callback tests exercise the target bodies directly. No end-to-end gameplay or visual acceptance is claimed.

scripts/verify-actor-image-sine-stream-and-ride-controller.py checked 960 particle streams, eight image filter cases and 48 ride cases per image. All three existing renderer tests passed, including the direct caller and unguarded final sync. scripts/verify-native-actor-image-sine-stream-and-ride-controller.py checked the live sources at O0/O2/O3 with 5,052 ride and eight image cases per profile. The particle fixture also ran with LTO and rejected eight wrong-code controls. The archive replay setup remains separate from live fixture imports.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
