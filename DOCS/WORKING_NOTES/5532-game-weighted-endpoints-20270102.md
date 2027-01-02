# Weighted endpoint motion

[advanceWeightedEndpoints](../../conker/src/game/generated_176A00.c#L450)
(`func_1514A594`) emits all 67 words directly. Capture damping and the
second live timestep, then reuse their locals for the first point's Y
and Z coordinates. As in [Note 5528](5528-game-blended-endpoints-20270102.md),
assigning the base coordinate within each addition preserves the retail
operand order. A volatile local keeps the weight store and three reloads
at sp+4. The early X snapshot precedes that store, preserving the overlap
case in [Note 2119](2119-game-dual-point-weighted-motion-match-and-private-weight-lifetime-20261106.md).

Only words 47, 49, 52, 53, 58, 59 and 63 changed in the raw owner.
The 33 other compact functions and both timestep bindings are unchanged.
The pool checker recognizes the new body digest and still rejects a
one-bit change at byte 212. The fitted object and private ELF and binary
matched baseline. Production retained all 1,502 object hashes.

Run [the verifier](../../scripts/verify-weighted-endpoints.py) under WSL
with Python assertions enabled. It checks Make output against the linked
slot and retail, then replays the original assembly and the current C.
The four tests cover 10,080 guest cases per body, 974 live timestep and
private weight overlap cases per body, 32 parent cases per body and 12,288 native
executions across O0, O2 and O3 with UBSan. Nine incorrect native
variants serve as controls. NaN comparisons use classification.
No hardware or live gameplay testing was performed.

Game reaches 4,586 direct functions. The project has 5,221 direct
matches and 698 guarded functions with 64,845 rows.
