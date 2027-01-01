# Selection pair event without a branch guard

[handleSelectionPairEvent](../../conker/src/game/generated_185560.c#L548)
(`func_15158FA4`) uses unsigned endpoint words for opcode 0x2D.
Reading the selection in each comparison yields the retail BNEL at +0x80
and removes the last guard from
[Note 4734](4734-game-selection-pair-event-20261228.md).
The first endpoint still wins ties and each identity store precedes its
tag read. This matters when the event and selection overlap.

Only +0x80 changed in the complete raw text. All 35 neighboring functions,
the 24-byte frame, two call bindings and the literal pool are preserved.
The pool verifier accepts the new complete text and function hashes as a
pair. Two separate byte changes, one at the branch and one at the start
of the owner, were rejected. The fitted object remains identical.

[The verifier](../../scripts/verify-selection-pair-event.py) requires zero
ledger rows and compares all 56 words and relocations against the assembled
original, fitted object and linked retail slot. Guest execution covered
54 words in 4,192 cases, including 128 aliases, 96 rebases and 192 caller
windows. The 32-bit native harness ran 2,064 cases and nine negative
controls per profile at -O0, -O2 and -O3. It models helper boundaries.
The wrong-swap control now keeps the current identity in place instead
of using the removed local variable.

Production Make preserved 1,475 object hashes, ELF, map, code image
and progress. All 5,919 converted functions match. The 67,108,864-byte US
ROM matches SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
Game has 60,690 rows across 718 functions. The total is 67,036 across 762.
Guard-free C reaches 5,157 of 5,919 (87.13%).

The same unsigned comparison approach did not resolve the inline
identity handler func_150AEDF8. Its +0x50 operand swap remains guarded.
