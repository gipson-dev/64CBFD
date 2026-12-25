# Actor release and collision trail construction

The unguarded count advanced to 4,510 of 5,919 (76.20%). The remaining 94,540 guard rows cover 1,409 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15060F28 | 176 | 39 | 7 | releaseActorAndResources |
| func_15107700 | 121 | 5 | 42 | createActorLinkedCollisionTrail |

The actor cleanup now declares the record in its non-null branch. This keeps both slot-state operations and the attachment reload after callbacks intact. The linked code has 58 direct call sites, including releases with reasons 0 and 1. The trail factory scopes the enabled flag to packet initialization while retaining the twelve-word interface, default duration, four-byte unaligned color copy and three direct calls.

scripts/verify-actor-release-and-collision-trail.py checked 297 unpadded words and 44 relocations. For each image, 1,536 releases reproduced the existing 695,296-byte callback transcript including the indirect slot table and attachment replacement. The trail model verified 420 cases, visiting all 119 reachable instructions. Words 17 and 92 are unreachable as in the original coverage inventory.

scripts/verify-native-actor-release-and-collision-trail.py ran the installed release source at -O2 and passed the installed factory body to the existing SDK32 fixture in a temporary directory. The factory passed 4,096 executions across -O0, -O2, -O3 and LTO plus the fixture's negative controls. The fixture's source_installed field describes its own installation activity. It receives the current source here. These checks use modeled services and do not cover live gameplay. The build still reports unrelated pointer/integer warnings in generated_133190.c.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
