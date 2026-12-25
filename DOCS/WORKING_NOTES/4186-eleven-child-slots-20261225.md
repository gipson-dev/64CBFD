# Eleven child slot cleanup

The unguarded count advanced to 4,522 of 5,919 (76.40%). The remaining 94,387 guard rows cover 1,397 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151B1918 | 35 | 1 | 6 | releaseElevenChildSlots |

func_151B0B88, func_151B1A58 and func_151B1A84 pass the owner record to func_151B1918. Reset the two owner fields before advancing to the slot array. Limit the lifetime of the current slot pointer to the callback and clear operations. The separate cursors preserve the 48-byte frame and callback order. The companion build for func_151B03B8 is unchanged.

scripts/verify-eleven-child-slots.py exercises all 2,048 occupancy masks and a callback that replaces the current child and fills the next slot, on both retail and linked images. scripts/verify-native-eleven-child-slots.py runs eight SDK32 tests per profile at -O0, -O2 and -O3 with UBSan, including every mask, duplicate children, mutation and repeated cleanup. The release service is modeled. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
