# Paired actor motion initialization

The unguarded count advanced to 4,520 of 5,919 (76.36%). The remaining 94,417 guard rows cover 1,399 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151951E0 | 210 | 13 | 15 | initializePairedActorMotion |

The first actor event dispatcher func_150D0E90 passes its pool actor to func_151951E0 and ignores the return. Copying identity immediately after setting state 40 and copying the link directly before updating flags eliminates the link temporary. The five unsigned random draws, resource registration and ordered transitions are unchanged. This equivalence covers separate actors and whole-record aliases.

scripts/verify-paired-actor-motion.py checks 612 cases on each of the retail and linked images against the guest model, including call snapshots and FCSR. scripts/verify-native-paired-actor-motion.py checks the installed body on 328 SDK32 cases each at -O0, -O2 and -O3 with strict aliasing and UBSan. All 11 negative controls failed as expected. Out-of-range float-to-unsigned conversions remain guest-only. Helpers are modeled and live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
