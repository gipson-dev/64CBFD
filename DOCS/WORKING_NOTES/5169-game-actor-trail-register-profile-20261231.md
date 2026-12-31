# Actor trail register profile

[sampleActorTrail](../../conker/src/game/generated_204660.c#L358)
(`func_151D7A38`) compares the ring capacity with the signed cursor
after calling the record integrator. Placing capacity first in the
equality and using the paired IDO profile `-Wo,-rege,5` for this function
recovers six more words. The sampler now emits 138 of 166 words directly.
The 200-byte frame and all three relocation sites are unchanged.

[verify-actor-trail.py](../../scripts/verify-actor-trail.py) checks the
Make selection and reconstructs the fitted object from the expected
register assignments, including the exchanged branch operands at word
120. It checks the ELF, US image, callback slot 16, dispatcher and integrator.

- The private replay used the candidate with the existing ring sampling
  model. It passed 1,889 guest cases covering all 165 reachable words,
  314 interrupted access prefixes, eight lazy-access cases and 96
  connected cases with the original integrator and dispatcher. Positive
  infinite progress was excluded because the loop would never terminate.
- The 32-bit native harness passed 264,704 cases per profile at -O0,
  -O2 and -O3. Gameplay and hardware were not tested.
- All 22 neighboring functions retained their compiler output. Four
  existing IDO pointer conversion warnings in the nearby wrappers
  remain. The complete fitted object and all 1,475 production object
  hashes, ELF, map, binary and progress CSV stayed identical. All
  5,919 converted functions matched with zero drift. Native names,
  Debugger floating-point checks and assembly retention passed.
  The 67,108,864-byte US ROM retained SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
