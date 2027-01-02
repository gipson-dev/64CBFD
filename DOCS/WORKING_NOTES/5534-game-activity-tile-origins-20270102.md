# Activity tile origins

[updateActivityTileOrigins](../../conker/src/game/generated_10CD70.c#L36)
(`func_150DF920`) emits all 172 words directly. The actor loop finishes
before the display-list scan, so the selector can hold the signed end
opcode in the second comparison. Short-circuit evaluation still checks
the texture command first. The selector is never read again as an actor
index. The only changes to the selected raw code are the operands at
words 96 and 104. All 12 relocations remain unchanged.

The [verifier](../../scripts/verify-activity-tile-origins.py) requires
both retail branch encodings, identical raw and fitted bytes and bindings,
and no ledger rows. It compares the bound compiler stream directly with
the retail ROM. The 305 guest cases reached 170 words across four rounding
modes. The signed division correction at words 142 and 143 cannot execute
for a byte. Caller tests cover all 43 words in 192 cases. Native checks
ran 8,192 executions across O0, O2, O3 and LTO and detected seven mutations.
These tests use bounded coordinates and a modeled floating-point environment.
No live gameplay or hardware acceptance is claimed.

The other 12 functions retained their bytes and relative bindings in
both profiles. The fitted object, private ELF and code binary matched
baseline. Production retained all 1,502 tracked object hashes and the US
ROM. Game reaches 4,587 direct matches. Overall 5,222 functions now
match directly, leaving 697 guarded functions and 64,843 guard rows.
