# Three map particle emitters match directly - 2027-01-02

The reference search in Note 5499 pointed to func_150E8470 (Note 5460).
Moving the first random flag into the emission branch as a byte and
reusing the sampled float for the zero motion components restored the
packet address and floating-point setup. The compound flag assignment
preserves the two random calls in separate statements. Slot 90 also
needs one sampled extent assigned to both axes.

| Table slot | Function | Native alias | Words | Bindings | Guards removed |
| --- | --- | --- | ---: | ---: | ---: |
| 32 | func_150AF328 | emitOrangeMapParticles | 239 | 27 | 11 |
| 73 | func_150B1F90 | emitKindOneMapParticles | 236 | 31 | 10 |
| 90 | func_150EC6B0 | emitGreenMapParticles | 238 | 27 | 19 |

## Verification

Run `python3 -B -m unittest tools.tests.test_game_map_particle_emitter`
from the root. Each callback has 979 guest cases and 133 SDK32 vectors
at each of -O0, -O2 and -O3. The current suite checks the callback
table and dispatcher, linked code, literal pools and independently
compiled IDO bodies. The original slot 90 historical reconstruction
fixture targets the earlier guarded revision.

Before installation, the Make recipes for all three owners preserved
26 neighboring raw functions with their bindings and all literal pools.
The fitted objects, private ELF and binary were identical. The map
matched after normalizing paths. The production build preserved the
1,454 linked and 48 retained object hashes, ELF, map, code and progress.
All 5,919 linked functions match. The US ROM remains 67,108,864 bytes
with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Guard-free C reaches 5,211 of 5,919 (88.04%). Another 117 direct
matches reach 90% at the current denominator.
