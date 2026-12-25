# Phase motion and path sampling

The unguarded count advanced to 4,507 of 5,919 (76.14%). The remaining 94,623 guard rows cover 1,412 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1515A11C | 71 | 8 | 2 | updateDualPhaseMotion |
| func_1519CDB0 | 110 | 3 | 3 | emitEffectsAlongPathRing |

The phase callback scopes the scale temporary to the phase update after both oscillator calls. Its owner keeps every neighboring body intact and moves one low relocation for D_800BE9A4 from byte 8508 to 8512. The path emitter scopes its record and owner pointers inside the ring traversal. Its three direct calls use spacing scales 0.25, 0.5 and 0.2. The raw owner retains all original relocation offsets. Both owner checks accepted their respective old and new snapshots and rejected mutations in each target and a neighbor.

scripts/verify-phase-motion-and-path-sampling.py checks 181 raw instructions and 11 relocations, with two additional zero alignment words in the linked path slot. Each image passed 256 phase cases and 192 ring cases with modeled helpers. The ring submits at most one effect per segment even when spacing is shorter than the segment. scripts/verify-native-phase-motion-and-path-sampling.py verified the installed bodies at -O0, -O2 and -O3. These checks do not cover live gameplay.

The owner build still reports pointer/integer warnings at unrelated func_15158A20 calls. Those sites were left unchanged.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
