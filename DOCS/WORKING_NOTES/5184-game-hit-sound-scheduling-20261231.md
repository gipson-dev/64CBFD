# Game hit sound scheduling - 2026-12-31

[applyActorHitResponse](../../conker/src/game_83300.c#L2202)
(func_1505B9C4) now emits 466 of 479 words directly. An IDO-only label
after the base sound store places the target and zero argument before
the call to func_1506E46C and the rule pointer spill in its delay slot.
The seven arguments and 104-byte frame are unchanged. The override
sound path still needs two scheduling guards. Two other scheduling
guards, seven stack corrections and two actor-state relocations remain.

## Verification

The [hit response verifier](../../scripts/verify-game-hit-response.py)
checks the recovered words at indices 300, 301 and 303, the call at
302, all 54 relocation sites and the remaining guards. Only these three
words changed in the raw function. The other 90 raw symbols and the
complete fitted object matched the previous build.

The private [Note 4789](4789-game-hit-response-stack-20261228.md)
fixture replayed 1,600 cases through 0x1505C7B0 and 0x1505D1A0 across
retail, raw and fitted code with modeled helpers. The native SDK32
builds reproduced the traces at -O0, -O2 and -O3 and each rejected
four mutations. No live gameplay or hardware tests were run.

Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without drift. The ledger
contains 66,529 modifying rows and 2,704 checks. The 67,108,864-byte
US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
