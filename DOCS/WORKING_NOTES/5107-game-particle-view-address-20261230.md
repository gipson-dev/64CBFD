# Game particle view address

[spawnConfigurableParticles](../../conker/src/game/generated_1A20A0.c#L279)
(`func_15175390`) calculates the heading relative to the selected view.
Applying the field offsets 0x2F8, 0x2FC and 0x300 before the unsigned
0x9A0 stride gives IDO the original register order at the view lookup.
The call interface and coordinate calculations are unchanged.

Compared with [Note 2445](2445-game-configurable-particle-constructor-guarded-match-20261114.md),
175 of the 370 words now match directly. The guard count drops from 219
to 195. Twelve retained rows expect a different temporary register.
The padder rejected a stale word at every one of these sites. The raw
184-byte frame, all 27 relocation sites and eight neighbors are unchanged.

Run [verify-configurable-particle.py](../../scripts/verify-configurable-particle.py)
with Python 3 from the repository root. For the historical proof, the
verifier maps the changed temporary fields and one commutative addition
back to the old compiler output and checks its complete hash and bindings.
It checks every live guard against the new raw and fitted objects. The
guest tests execute the new instructions without that mapping.

The replay passed 1,152 guest cases, 63 directed cases, eight arithmetic
boundaries and 720 cases across the five original caller windows. The
installed program passed 363 memory access boundaries and 48 connected
ground-query failure cases. Native checks passed 639 cases per profile
at -O0, -O2 and -O3. Both test paths rejected three mutations. Guest
coverage reached 366 of 370 retail words. The native test does not claim
portable behavior for a surface pointer left unwritten by a failed query.

The private and production links reproduced the baseline ELF. All
1,475 object hashes remained unchanged. All 5,919 converted functions
match with zero drift. The 67,108,864-byte US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
