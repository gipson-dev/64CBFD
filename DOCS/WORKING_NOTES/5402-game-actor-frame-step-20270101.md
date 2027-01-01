# Actor texture frame step

[updateActorTexturesAndPalettes](../../conker/src/game_83300.c#L4241)
(func_15061B4C) steps the texture offset for actor 0x2C. Subtracting
the negated direction puts the offset first in the addition at +0x380.
Both fields are signed bytes. Integer promotion keeps the negation
and intermediate sum within signed int range. The direction reversal
at offsets 0 and 41 is unchanged.

Only word 224 changed across the 86-function raw object. All 56
relocation sites, symbol layouts and the 184-byte frame are intact.
IDO emits 550 of 554 words directly. Four remaining guards at +0x3B0,
+0x3B4, +0x3B8 and +0x3C0 schedule the actor 0x3A model load, constant
rate copy and phase address. Trials with scalar loads and alternate
branch boundaries failed to restore that schedule.

## Verification

- From the repository root run
  `python3 -B -m unittest tools.tests.test_game_actor_visuals_15061b4c`.
  The fixture checks the raw instruction directly, verifies the four
  remaining sites and compares the linked slot and both callers.
- All 256 modeled retail and raw traces agreed with native output at
  -O0, -O2 and -O3. Four mutations changed the result, including a new
  reversed-direction control. No live gameplay test was run.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5407-private.
