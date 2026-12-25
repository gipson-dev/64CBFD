# Ground explosion draw order

The unguarded count advanced to 4,437 of 5,919 (74.96%). The remaining 95,238 guard rows cover 1,482 C functions. At this denominator 3 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15103E40 | 202 | 17 | 4 | emitGroundExplosionEffects |

The wrappers at 0x1506AB7C and 0x1506ABC4 pass modes one and two. The actor path at 0x15070C40 supplies a position on its own stack. The seven-argument interface is unchanged. The compiler-specific pattern from Note 4154 resolves the issue left open in Note 4129. IDO assigns the float samples inside the submissions, preserving the retail spill at 0x44. Native C explicitly draws the ground intensity before the lifetime.

Run python3 -B scripts/verify-ground-explosion-draws.py for 420 guest cases per image. They reach 197 of 202 matched words. Both paths skip a duplicate move at word 92 and the bounded 200 to 255 draw skips the unsigned correction at words 185 to 188. The slot ends in two alignment words. Run python3 -B scripts/verify-native-ground-explosion-draws.py for 377 SDK32 cases at each of O0, O2 and O3. Tools commit 8612dd17 adds a strict mode that rejects all ten mutations, including swapped integer draws. The historical mode still passes its nine controls. Helpers were modeled and live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
