# Game region sampler exits

[sampleRegionBounds](../../conker/src/game_357F0.c#L26) (`func_15008340`)
keeps the five-argument interface and four sampling modes documented in
[Note 3404](3404-game-region-sampler-match-20261219.md). The rectangular
and base-relative radial arms now end in labeled returns. IDO restores
the return address in each branch delay slot without inserted loads.

Raw length increased from 317 to 319 words. The 80-byte frame and all
36 relocations are preserved after accounting for the dispatch NOP.
Of the previous 38 guards, 32 remain. Four schedule the mode dispatch
and omit one NOP, 24 schedule unsigned conversions and four reorder
the cosine arguments. The fitted 318 words and two alignment words match
the 1,280-byte slot at ROM 0x357F0. No new guard-free credit.

## Verification

- Run `PYTHONPATH=. python3 -m unittest tools.tests.test_game_sample_region tools.tests.test_game_region_emission`
  after building. Five tests passed. The raw IDO and linked versions
  each passed 2,048 guest cases with controlled timer, RNG and trig
  results. Checks include helper order, output boundaries, all four modes,
  constants and six retail call sites.
- A private SDK32 replay used the same 2,048 input vectors at each of
  -O0, -O2 and -O3, checking call order, angles and output words.
  These checks do not exercise live hardware timing or gameplay.
- The fitted object matched the previous object. Production Make preserved
  all 1,475 objects, ELF, map, binary and progress CSV. All 5,919 converted
  functions match with zero drift. The 67,108,864-byte US ROM retained
  SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
