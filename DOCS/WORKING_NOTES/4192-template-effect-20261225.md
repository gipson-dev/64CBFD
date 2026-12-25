# Template effect construction

The unguarded count advanced to 4,531 of 5,919 (76.55%). The remaining 94,252 guard rows cover 1,388 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151A9390 | 169 | 5 | 10 | createTemplateEffect |

createTemplateEffect uses two unsigned byte flag temporaries for values bounded by 8. The request layout, 152-byte frame and independent secondary effect remain unchanged. The direct callers at 0x15014204, 0x15025208 and 0x15027740 use either a record or an explicit position.

scripts/verify-template-effect.py checks 169 words and five relocations and runs 704 cases per image through func_15014144, including rejected selectors and allocation failure. scripts/verify-native-template-effect.py runs the installed suite covering 1,794 guest cases, 16 checks across the other two caller windows, 12 overlap cases and 291 access prefixes. Both padding paths, four layouts, 12 GNU links and all 22 neighbors passed. All six SDK32 profiles exercised the named function on 450 cases and detected seven mutations. External services are modeled. The record caller still declares a wider lifetime argument and passes -1. These guest checks do not establish whole-project native ABI compatibility or live gameplay.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
