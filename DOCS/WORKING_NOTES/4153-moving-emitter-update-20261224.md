# Moving emitter update without retail word guards

The unguarded count advanced to 4,433 of 5,919 (74.89%). The remaining 95,369 guard rows cover 1,486 C functions. At this denominator 7 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151342BC | 261 | 19 | 5 | updateMovingEmitter |

The update pointer at ROM 0x230788 belongs to descriptor 0x28. The retail walker calls the update with one emitter pointer as described in Note 3887. Reading the owner directly across the call-free validation block restores the saved position slot at 0x6C. The IDO matrix address now uses the same 32-bit addition as the constructor. Native builds retain pointer arithmetic and explicitly ordered coordinate draws. The separate func_151422DC call still produces IDO warning 712 for pointer arguments.

Run python3 -B scripts/verify-moving-emitter-update.py to check the compiler slot and 1,024 guest cases per image. The cases cover all six flag bits, including 128 calls through the retail list walker. Run python3 -B scripts/verify-native-moving-emitter-update.py to replay guest traces at O0, O2 and O3. Each build rejected mutations to the elapsed cap and the matrix stride. The tests model external helpers. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
