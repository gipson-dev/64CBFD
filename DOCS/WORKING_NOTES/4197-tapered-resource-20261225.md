# Tapered resource constructor

The unguarded count advanced to 4,537 of 5,919 (76.65%). The remaining 94,153 guard rows cover 1,382 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15156190 | 126 | 2 | 50 | createTaperedResource |

This supersedes the 50 guards in [Note 2806](2806-game-tapered-resource-constructor-guarded-match-20261201.md). A Vtx pointer selects the three template vertices immediately after allocation. The tip uses the end color and both base vertices use the start color. A local typed view preserves the five-argument void-pointer interface, and the position copy uses the original 72-byte frame. No duplicate resource pointer or extra store is needed.

scripts/verify-tapered-resource.py verifies the four direct calls at ROM offsets 0xDFBD0, 0xE1250, 0x1810E8 and 0x183850. It compares 352 packet cases per image including allocation failure, input mutation, wrapped sizes and overlapping storage. Another 24 cases execute the allocator and bzero and 12 exercise the wrapper func_15156388 per image. Other callers are checked statically. Lower-level providers are modeled. scripts/verify-native-tapered-resource.py checks all packet and object bytes on 304 non-overlapping SDK32 cases each at -O0, -O2 and -O3 and detects five mutations. The tests cover finite inputs and do not establish live rendering.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
