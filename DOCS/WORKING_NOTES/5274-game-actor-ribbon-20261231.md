# Actor ribbon initialization - 2026-12-31

[drawActorRibbon](../../conker/src/game/generated_1FA770.c#L2160)
(func_151D014C) clears progress before copying the starting position.
These independent locals feed the six-segment loop. Testing all 120
orders of the five initializers yielded a best result of 346 guards,
down from 350. Direct matches increased from 139 to 143 of 489 words.

## Verification

- The primary IDO object preserved the 328-byte frame, 48 neighbors
  and all relocations outside the function. The target retained 38
  relocation sites. The [ribbon verifier](../../scripts/verify-actor-ribbon.py)
  checks the seven literal pairs against the compact pool and the linked
  US addresses. IDO's false branch now targets word 228. Retail targets
  word 229 with a different delay slot.
- The raw, fitted and US streams passed 544 guest cases, with 256
  ribbons rendered in the model. The direct retail runs covered 487
  of 489 words, excluding 35 and 228. Dispatcher runs covered all 20
  parent words. SDK32 native tests passed 256 vectors both directly
  and through the caller at -O0, -O2 and -O3. All 30 negative controls
  were detected. The native harness models ten helpers. No hardware
  or visual gameplay test ran.
- All 1,475 production objects, ELF, map, binary and progress CSV matched
  their snapshots. All 5,919 converted functions matched without drift.
  The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
