# Cyclic weight profiles direct match

[buildCyclicWeightProfiles](../../conker/src/game/generated_B3020.c#L2773)
(`func_1508BC20`) now clears the row scratch array before assigning
direction, initial weight and delta. The step is a private scalar.
Removing its volatile qualifier lets IDO place the reload after the
two constants and before the first clear. IDO still divides and stores
the step before the row test, including when no rows are active.

Both guards from [Note 4849](4849-game-cyclic-weight-count-20261229.md)
are gone. The selected normal profile changed only words 43 and 46.
The other profile changed only offsets +0xb4 and +0xc0 within this
function. Both retained their symbol layouts, relocations, neighboring
text and data. Debug metadata changed. The fitted object, ELF, map,
binary, progress and all 1,502 tracked object hashes stayed identical.

Run `python3 -B scripts/verify-cyclic-weights.py` after building US.
The verifier checks the absence of guards, all 189 raw words and six
relocations, the 136-byte frame through the full code digest, and
the retail slot. Both streams passed 200 guest cases, 30 connected
RNG cases and 12 caller windows. Native tests passed 88 cases each
at -O0, -O2, -O3 and -O2 with UBSan. Three mutations were rejected.
These are modeled checks and do not establish gameplay behavior.

Direct C reaches 5,233 of 5,919, including 4,598 Game functions.
686 functions retain 64,797 guard rows.
