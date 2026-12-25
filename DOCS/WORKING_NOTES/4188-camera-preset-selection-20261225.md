# Camera preset selection

The unguarded count advanced to 4,525 of 5,919 (76.45%). The remaining 94,360 guard rows cover 1,394 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15123568 | 90 | 7 | 7 | updateCameraPresetSelection |

updateCameraPresetSelection handles the forced preset, decrements the cooldown, and cycles through enabled presets when the camera and actor conditions permit. Naming the final decision shouldCyclePreset gives IDO the retail branch schedule. Both direct calls at 0x15122F40 and 0x1512819C pass the camera pointer. The native alias retains the address symbol for the retail linker.

scripts/verify-camera-preset-selection.py compares all 90 words and seven relocation bindings. It runs 268 guest cases per image with 88 words visited and checks four cases per two-instruction caller window. scripts/verify-native-camera-preset-selection.py verifies the compiled symbol with nm and runs the installed SDK32 body with strict aliasing and UBSan across 174 cases and five negative controls per profile at -O0, -O2 and -O3. Helpers are modeled. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
