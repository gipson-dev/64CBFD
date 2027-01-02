# Attachment context trace - 2027-01-02

Run `python3 -B scripts/verify-game-attachment-points.py` in the
verification environment. The [verifier](../../scripts/verify-game-attachment-points.py)
now compares the recorded memory traces for func_1518A094 after translating
only the raw SP+0x38 context home to retail SP+0x3C. Every access to either
slot must be a full word at the selected home and carry object + 0x170.

| Call | Save and reload word indices |
| --- | --- |
| Resource lookup | 10, 11 |
| Subtype callback | 35, 37 |
| First transform | 58, 63 |

The second transform has no further context use. All eight combinations
of these three call paths occurred in 2,048 modeled guest cases per body.
The 1,024 dispatcher windows exercise the removal decision only. Each
SDK32 profile (-O0, -O2, -O3) passed 1,536 fixtures and eight negative
controls under UBSan. Native coverage excludes invalid negative indices.

Declaration order, context reassignment, callback temporaries and local
matrix table variants failed to improve the six differences. Inlining
the subtype alone moved the context slot to SP+0x34 and shortened the
frame from 80 to 72 bytes. Some callback variants kept the 80-byte frame
but moved the context down to SP+0x34, away from SP+0x3C. A future
trial needs to preserve the callback byte at SP+0x4B and the matrix
pointer at SP+0x44. Keep all six guards. No production changes or new
matching credit.
