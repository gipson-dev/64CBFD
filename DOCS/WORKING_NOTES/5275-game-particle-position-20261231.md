# Particle position scheduling - 2026-12-31

[spawnConfigurableParticles](../../conker/src/game/generated_1A20A0.c#L279)
(func_15175390) writes the X coordinate before slot, flags and state.
The lifetime RNG call still follows all six stores. Testing all 720
field orders reduced the guard count from 195 to 191. IDO now matches
179 of 370 words directly.

## Verification

- The [verifier](../../scripts/verify-configurable-particle.py) checks
  the two delay slots and the third entry after randomized height.
  The historical proof receives the previous instruction order.
  Guest tests run the actual new IDO stream against the US reference.
  The 184-byte frame, 27 relocation sites and eight neighbors were preserved.
- Tests passed 1,152 semantic cases, 63 directed cases, eight boundary
  cases and 720 caller cases. Coverage reached 366 of 370 retail words.
  The 24 unwritten surface cases are retail-only. Native -O0, -O2
  and -O3 passed 639 cases each with undefined behavior checks.
  No hardware or visual gameplay test ran.
- All 1,475 production objects, ELF, map, binary and progress CSV matched
  their snapshots. All 5,919 converted functions matched without drift.
  The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
