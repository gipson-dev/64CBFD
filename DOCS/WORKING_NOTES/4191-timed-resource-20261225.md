# Timed resource update and release

The unguarded count advanced to 4,530 of 5,919 (76.53%). The remaining 94,262 guard rows cover 1,389 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1513B798 | 41 | 5 | 2 | updateTimedResource |

Both retail tables at 0x8008C008 and 0x8008C5B8 register updateTimedResource beside the resource renderer. The signed byte callback index is promoted to s32. The u8 shouldRelease flag occupies the original byte stack slot. Timer expiration skips dispatch, index -1 skips a missing callback, and a zero callback result releases the resource.

scripts/verify-timed-resource.py checks both registrations, all four callback addresses, 41 words and five relocations. Each image passed 1,440 cases including timer wrap and callback register clobbers. scripts/verify-native-timed-resource.py calls the installed definition by its native name with 92,160 cases per profile at -O0, -O2 and -O3, covering all 256 flag bytes. Callback and release services are modeled. Gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
