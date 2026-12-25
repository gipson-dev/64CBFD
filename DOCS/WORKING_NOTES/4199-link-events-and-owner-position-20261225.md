# Link event callbacks and linked-owner position

The unguarded count advanced to 4,542 of 5,919 (76.74%). The remaining 94,077 guard rows cover 1,377 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151419D0 | 43 | 1 | 1 | handleEmbeddedLinkEvent |
| func_151D2E5C | 41 | 1 | 1 | handleRecordLinkEvent |
| func_151B3F28 | 45 | 2 | 44 | readLinkedOwnerPosition |

Both event handlers compare the stored endpoint directly and retain the incoming first identifier for the reverse replacement. Command zero removes the owner on either matching key. Command 0x2D exchanges the endpoint and selector together. Their retail registrations are at ROM offsets 0x22F460 and 0x230BE8. The position callback at 0x2345B0 scopes the link to enabled reads and loads the default Y value directly. This supersedes the guard details in Notes 149, 140 and 1196. Enabled mode still requires a valid link pointer.

scripts/verify-link-events-and-owner-position.py checks 9,216 link cases, 1,728 position cases and three calls through func_151B3184 on each image. Removal is modeled. The two event handlers are exercised directly after checking their registered addresses. scripts/verify-native-link-events-and-owner-position.py checks 786,432 link cases, 196,608 position cases and two overlapping outputs at each of -O0, -O2 and -O3. The native selector test uses the first byte of the native union, while the guest tests use big-endian memory. These checks do not establish native fault ordering or gameplay.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
