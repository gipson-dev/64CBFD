# Horizontal camera offset and delayed restore

The unguarded count advanced to 4,529 of 5,919 (76.52%). The remaining 94,264 guard rows cover 1,390 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1512B730 | 248 | 14 | 41 | updateHorizontalCameraOffset |

func_1512AD54 calls updateHorizontalCameraOffset at 0x1512AFA4 with the camera and its offset at +0x3EC. Read the left edge state before the two edge values and keep the preset limit in the contact branch. The state names now distinguish all four edges. The direction resolves equal horizontal distances. A timer that reaches zero during the update restores the saved camera settings on the next eligible frame.

scripts/verify-horizontal-camera-offset.py checks all 248 words and 14 relocations. It runs 768 two-frame sequences per image over the 16 edge masks, four initial directions, three distance pairs, two tick values and two modes. scripts/verify-native-horizontal-camera-offset.py compares twelve results per frame against the guest trace at -O0, -O2 and -O3. Both camera test suites passed all six tests. Guest and native checks from Note 4189 also passed again. Gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
