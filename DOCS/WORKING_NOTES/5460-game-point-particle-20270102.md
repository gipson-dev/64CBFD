# Point particle callback matches directly

Starting at 2fcb4db63, [emitParticlesAtSavedPoint](../../conker/src/game/point_particle.c#L44)
(func_150E8470) emits all 237 instructions directly. The flag temporary
belongs to the emission branch. Copying the position before clearing
velocity groups the six velocity and acceleration stores. Together these
changes recover the original delay slot and store order.

The callback uses the same separate literal compilation rule as the
other emitters in generated_113D60. Its 0.001f constant binds to
D_800A1374. Moving the literal out of the primary unit reduced eight
existing low-half addends in func_150E93DC by four bytes. Those eight
expected inputs were updated without changing replacement words.
No other primary neighbor changed. The fitted object is byte-identical.

## Verification

The [verifier](../../scripts/verify-point-particle.py) checks raw words,
23 bindings and the literal pool. The shared child pool verifier checks
callback table entry 40, linked retail bytes, boundary relocations and
the adjacent callbacks. The MIPS replay covered 128 inputs with varying
initial credit, frame delta and allocation success. It checked the strict
threshold, draw order, definition fields, payload copies and remainder.
The [native fixture](../../scripts/verify-point-particle.c) passed 128 cases
at each of O0, O2 and O3. Changing the threshold, velocity or multiplier
caused the expected failures. These tests use controlled random values.
No gameplay or hardware test ran.

Targeted Make preserved 1,475 production object hashes, ELF, binary, map
and progress CSV. All 5,919 linked routines matched. The complete
67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Next leads

The private declaration scope screen covered 270 groups with length edits.
It generated 4,292 variants for 134 routines. Failed batches accounted
for 286 entries. Thirty routines improved their minimum word and binding
edit distance. The closest remaining lead, func_151D6BFC, dropped from
nine edits to four in a batch. Verify it in its complete unit before use.
