# Actor slot selection and scene view rendering

The unguarded count advanced to 4,539 of 5,919 (76.69%). The remaining 94,123 guard rows cover 1,380 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1508C9CC | 47 | 8 | 14 | selectNextEligibleActorSlot |
| func_1510FEA0 | 267 | 79 | 16 | renderSceneView |

The selector keeps its signed result, do/while scan and cursor update. Reading the count and context directly recovers the register order. The command 3 path in func_1509E3DC calls it at ROM 0xCB938. The view renderer uses the selected player address directly for orientation and position. Its only direct call is in func_15019464 at ROM 0x469E4. Its 72-byte frame and the selector's frameless layout match retail.

scripts/verify-actor-selection-and-scene-view.py runs 6,064 selector cases, 116 returning caller windows and 480 view cases per image. It checks all 47 selector words are reached. The view tests cover the clear, early return, fill, limit and callback paths, including wrapped angles and preserved RGB padding. scripts/verify-native-actor-selection-and-scene-view.py checks 2,520 selector vectors, all 65,536 exclusion masks and the 480 display lists at each of -O0, -O2 and -O3. Out-of-range signed cursor and shift behavior is only tested on the guest. Rendering services are modeled. The view caller is checked statically and live rendering is untested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
