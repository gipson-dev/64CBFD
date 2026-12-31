# Game ground impact effects - 2026-12-31

[spawnGroundImpactEffects](../../conker/src/game/generated_176A00.c#L809)
(func_1514B364) emits 283 of 312 words directly, up from 281. The IDO
label keeps the origin copy together without changing the order of actor
reads. Assigning integer one to the burst float produces the same value
and gives the later flash constants their retail registers, f0 and f2.

The [verifier](../../scripts/verify-ground-impact-effects.py) derives
all 29 guards by permuting intact words and their relocations. It
checks both Game call sites, all 35 relocations and the linked slot.
Raw and retail-equivalent linked code agreed across 128 paired cases,
including 102 hits. The 32-bit native tests checked initialized fields
at -O0, -O2 and -O3 and detected six mutations. Helper calls were
modeled. Gameplay and hardware were not tested.

Tools commit 1d968183 adds raw replay and the new body hash to the
split owner check. The 33 other raw definitions and two split routines
were preserved. The literal pool and its bindings stayed intact.
A deliberate change to the ground probe body was rejected.

Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without address drift.
The ledger contains 66,290 modifying rows and 2,704 checks. The US ROM
matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
