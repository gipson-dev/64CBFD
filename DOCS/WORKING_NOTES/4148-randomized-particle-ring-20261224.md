# Randomized particle ring

The unguarded count advanced to 4,423 of 5,919 (74.73%). The remaining 95,451 guard rows cover 1,496 C functions. At this denominator 17 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151718F0 | 193 | 8 | 193 | emitRandomizedParticleRing |

The four direct calls in generated_19E040.c and generated_197120.c pass palette zero with counts of 4, 10 or 20. As documented in [Note 1424](1424-randomized-ring-emitter-guarded-byte-match-20261016.md), the staged color holds only one RGB triple. Nonzero palette selectors remain outside the supported caller contract.

Declaring the truncated height first and computing the byte offset before the phase step puts the staged color at sp + 0xF4 in the 320-byte frame. IDO emits all 193 words directly. The 193 removed CSV rows comprised eight replacements and 185 unchanged word checks. All three random draws remain separate and ordered.

Run python3 -B scripts/verify-randomized-particle-ring.py for raw compiler checks and 12 cases per guest image. Run python3 -B scripts/verify-native-randomized-particle-ring.py for the same cases at O0, O2 and O3. With modeled trigonometry, RNG and particle factory calls, both tests check phase increments, argument order and all 31 particle parameters for two RGB triples and counts of -1, 0, 1, 4, 10 and 20. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
