# Textured trail sample scheduling - 2026-12-31

[drawTexturedTrail](../../conker/src/game/generated_1FA770.c#L1896)
(func_151D1C98) computes the first Z offset before the X offset and
reads both phases before scaling the next sample level. Neither change
moves a vertex store, texture wrap or helper call.

Direct matches rose from 153 to 165 of 361 words. Twelve guard rows were
removed and 17 expected words changed. The 232-byte frame and all 12
compact relocation sites stayed intact.

## Verification

- [Current build verifier](../../scripts/verify-textured-trail.py) checks
  fresh IDO output, all 196 guard rows, the linked slot, the dispatch
  table and the indirect call with its delay slot.
- A private driver reused the textured trail guest and SDK32 fixtures
  with the current candidate. Retail, raw and fitted streams passed 624
  profiles each, including 336 dispatcher profiles. All 361 words were
  visited. The retail and fitted streams passed 3,280 interrupted runs.
  The tests detected all 40 store mutations.
- Native tests exercised 288 inputs directly and through the C dispatcher
  at -O0, -O2 and -O3. All 1,728 entries passed and all 30 negative
  controls were detected. External helpers were modeled.
- All 48 other functions in the primary compact object retained code and
  bindings. The production build also compiled the motion sampler, height
  fade and ground emitter. All 1,475 objects, ELF, map, binary and progress
  CSV matched their snapshots. All 5,919 converted functions matched
  without drift. The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
