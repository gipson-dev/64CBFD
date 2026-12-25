# Oriented edge and projected collision position

The unguarded count advanced to 4,513 of 5,919 (76.25%). The remaining 94,509 guard rows cover 1,406 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_150B0A60 | 117 | 4 | 5 | sampleOrientedOwnerEdge |
| func_15108E10 | 123 | 5 | 15 | updateProjectedCollisionPosition |

The edge sampler separates the lateral offset from the first branch's forward offset. Its parent calls it at ROM offset 0xDE3D4. The projection callback has an address entry at ROM offset 0x22FBD0. Its vertical ray delta is initialized after projection and the 12-byte gap between the output and matrix keeps the output at sp+0x58. Removing that gap displaced the output, so the shorter layout was rejected.

scripts/verify-edge-and-projected-position.py checked all 240 raw instructions and nine relocations. Both images passed 1,188 edge and 680 projection cases, including connected random draws, overlapping arguments and hit fallback. The projection model visited all 122 reachable words. Word 115 is unreachable.

scripts/verify-native-edge-and-projected-position.py ran both installed bodies through the SDK32 fixtures. The sampler passed 2,898 executions at -O0, -O2 and -O3, and the projection callback passed 4,096 including LTO. All six sampler and eight projection negative controls were effective. The tools fixture now recognizes the pointer-based height read when injecting its wrong-delta control. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
