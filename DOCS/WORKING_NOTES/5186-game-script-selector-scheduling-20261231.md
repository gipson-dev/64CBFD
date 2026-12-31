# Game actor script selector scheduling - 2026-12-31

[executeActorScriptFieldCommand](../../conker/src/game_A28B0.c#L2296)
(func_15079B30) emits 246 of 253 words directly. Two IDO-only labels
keep the address load for D_800C3E78 in the selector branch delay slot
and let the current actor path skip the address reload after the lookup.
The [previous version](4583-game-actor-script-fields-20261227.md)
needed ten guards. Three now schedule the selector constant, zero
branch and delay slot. Four bind the two jump tables. The frame remains
48 bytes and all 72 fitted relocation sites are preserved.

## Verification

The [verifier](../../scripts/verify-15079b30-script.py) checks both
three-word sequences. IDO branches at word 5 with displacement 2.
Retail branches at word 4 with displacement 3. Both reach word 8.
After relocation the rest of the function matches retail, as do all
18 jump-table entries covering 17 distinct destinations.

Retail, linked and raw IDO streams each passed 240 cases through
the script interpreter, including the reused stack slot. Native SDK32
ran 7,936 counter and invalid-field calls plus 24 special-field calls
per profile at -O0, -O2 and -O3. No live gameplay or hardware tests
were run. The other 209 raw functions, read-only data and complete
fitted object remained byte-identical.

Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without drift. The ledger
contains 66,501 modifying rows and 2,704 checks. The 67,108,864-byte
US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
