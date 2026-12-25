# Projectile motion and view-aligned quad construction

The unguarded count advanced to 4,410 of 5,919 (74.51%). The remaining 95,836 guard rows cover 1,509 C functions. At this denominator 30 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151C4510 | 19 | 0 | 15 | advanceProjectilePosition |
| func_1513EAD8 | 183 | 7 | 3 | buildViewAlignedQuad |

The projectile creation and update paths call the position integrator at extracted image offsets 0x1EFB90 and 0x1EFC58. Both use the ProjectileSetup block at projectile offset 0x110. Reading its named velocity fields and adding each scaled component to the corresponding position at offset 0x34 recovers all 19 words. Both callers and the prototype now use the existing setup type. The guest argument layout is unchanged.

The wrappers func_1513EDB4 and func_1513EDE4 select ordinary and rotated vertex order. Placing actor width first in the two view products and actor height first in the lower extent product recovers the remaining three words. Fresh buffers copy the 64-byte template twice. Reused buffers retain their texture and color fields.

Run python3 -B scripts/verify-projectile-motion-view-quad.py for 202 raw words, seven relocations and ten cases per image. Run python3 -B scripts/verify-native-projectile-motion-view-quad.py for 32-bit checks at O0, O2 and O3 with trapping undefined behavior checks. The tests cover four elapsed times, both vertex orders and fresh, reused or unavailable buffers. Allocation is modeled. Live gameplay and rendering were not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
