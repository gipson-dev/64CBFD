# Game volume samplers

| Native name | Retail symbol | Raw words | Guards before | Guards now |
| --- | --- | ---: | ---: | ---: |
| [sampleTrailVolumeBounds](../../conker/src/game_16EE20.c#L754) | func_151432BC | 254 | 13 | 0 |
| [sampleDescriptorPosition](../../conker/src/game_16EE20.c#L1224) | func_1514470C | 218 | 14 | 4 |

Labeled returns let IDO reload the return address in both exit branch delay
slots of each routine. Masking the random angles to eight bits before
storing them recovers the trail sampler's radial and centered schedules.
The descriptor sampler reuses height for the angular period after the third
random draw. Only the spherical angle stores and reloads still move by
four bytes at word indices 176, 178, 181 and 182. Both routines retain
their 14 original relocation sites and their original calling conventions.

## Verification

- Run `PYTHONPATH=. python3 -m unittest tools.tests.test_game_descriptor_position_writer`
  after linking. All 12 tests passed. The owner check validates raw words,
  references, fitted output, ELF and retail bytes for both slots.
- The trail sampler passed 1,612 guest cases against the reference.
  A private replay adapted the existing area sampler harness to the current
  cosine parameter name and labeled exit. Across -O0, -O2 and -O3 it ran
  3,996 direct native calls and 3,072 through the wrapper with modeled
  randomness. All 24 negative controls were detected.
- Private assembly with all five companion units reproduced the prior
  object. The production Make rebuild preserved all 1,475 objects, ELF,
  map, binary and progress CSV. All 5,919 converted functions match with
  zero drift. The 67,108,864-byte US ROM retains SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
- Assembly retention and Debugger floating-point regressions passed.
  The existing pointer assignment warning at the call to func_15144B34
  is outside the two samplers. No gameplay or hardware test was performed.
