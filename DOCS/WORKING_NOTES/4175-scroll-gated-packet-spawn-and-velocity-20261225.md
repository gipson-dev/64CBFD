# Preset scrolling, gated player packets, spatial allocation and velocity

The unguarded count advanced to 4,503 of 5,919 (76.08%). The remaining 94,641 guard rows cover 1,416 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_150C4E9C | 228 | 16 | 8 | updatePresetTextureScroll |
| func_15143E94 | 98 | 13 | 11 | submitGatedPlayerPacket |
| func_151A8B20 | 115 | 10 | 6 | allocateSpatialEffect |
| func_150D6CC4 | 103 | 8 | 7 | integrateLinkedOwnerVelocity |

The scroll callback scopes the coordinate used when decelerating. The player packet keeps its index outside the block for the packet and player count. The allocator scopes X and Z to the spatial lookup. The velocity callback captures the prior vector after validating its link and copying the target position. The extracted image has scroll and velocity pointers at 0x22D90C and 0x22E298. The player helper has direct calls at 0xE7F3C and 0xE8168. The allocator has four direct calls including 0x3F544 and 0x187F08.

scripts/verify-scroll-gated-packet-spawn-and-velocity.py checks 7,552 cases per image. scripts/verify-native-scroll-gated-packet-spawn-and-velocity.py exercises installed sources at O0/O2/O3. The allocation fixture runs with both strict and relaxed aliasing and catches seven mutations. Its checks exclude 30 retained bytes. The finite velocity fixture rejects eight mutations. The image checks verify instructions, and the native player fixture only checks defined packet fields. No gameplay or visual acceptance is claimed.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
