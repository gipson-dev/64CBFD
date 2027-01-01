# Tail reference event without a branch guard

[handleTailReferenceEvent](../../conker/src/game/generated_1E73B0.c#L218)
(`func_151BA468`) compares the identity bits as unsigned words at each
endpoint. Both comparisons precede any write on their path. The first
match still wins if the endpoints are equal. IDO emits the retail branch
at +0x8C, removing the final guard from
[Note 4732](4732-game-offset-reference-event-20261228.md).

The primary compile changes only that word. The alternate register profile
changes a word at +0x94 inside the same unused copy. Both preserve all 54
neighbors and their relocations. The selected 44 words, 24-byte frame and
release call at +0x50 match. The pool check and complete fitted object pass.

[The verifier](../../scripts/verify-offset-reference-event.py) checks the
raw function against the fitted and retail streams and requires no guards.
Its missing-second-endpoint control now targets the unsigned comparison.
The guest replay passed 19,440 root cases across seven overlap layouts,
288 release cases, 3,072 caller cases and 40 fault prefixes. The native
32-bit checks passed 1,572,864 handler and 131,072 caller cases at each
of -O0, -O2 and -O3 and rejected ten controls. External services are modeled.

Targeted production Make preserved 1,475 object hashes, ELF, map, code
image and progress. All 5,919 converted functions match. The full US ROM
matches SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
Game has 60,691 rows across 719 functions. The total is 67,037 across 763.
Guard-free C reaches 5,156 of 5,919 (87.11%).
