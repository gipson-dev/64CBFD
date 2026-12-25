# Scaled radial effect and linked billboard trail

The unguarded count advanced to 4,524 of 5,919 (76.43%). The remaining 94,367 guard rows cover 1,395 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15013DE8 | 109 | 22 | 4 | submitScaledRadialEffect |
| func_150D3A68 | 347 | 18 | 16 | updateLinkedBillboardTrail |

func_1501396C dispatches D_80082ECC[14] to submitScaledRadialEffect. The record supplies signed coordinates and two scales for the packet passed to func_15149550. Group the code and delta assignments into sequenced expressions to recover the retail store schedule. func_15147740 selects updateLinkedBillboardTrail through D_8008A23C[13]. Restrict the sample pointer to the ring update and the motion pointer to the active-zero branch. Both scopes matter for neighboring func_150D4300. Its existing guards and output remain unchanged.

The native names describe verified behavior and retain the address symbols in the retail build. scripts/verify-radial-effect-and-linked-trail.py checks 584 radial cases and 1,536 trail cases on each image, including 768 through the trail dispatcher. scripts/verify-native-radial-effect-and-linked-trail.py calls both named definitions through cbfd_function_names.h, checking 547 radial cases and 1,536 trail cases per profile at -O0, -O2 and -O3. Four radial controls and both trail mutations were detected. External helpers are modeled. Gameplay visuals were not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
