# Game trail emitter stores

[updateTrailEmitter](../../conker/src/game/generated_EDE60.c#L113) (func_150C0C38) now emits 332 of 344 words directly, up from 327 in [Note 4491](4491-game-trail-emitter-index-20261227.md).

Set callback slots 2 through 5 before initializing acceleration. The five stores at words 147 through 151 now match. Four existing guards at words 143 through 146 expect the new store order. No new offsets require guards. The remaining 12 cover sentinel and emit initialization, positive-zero register reuse and store scheduling. Using uniform zero literals shortened the function to 343 words and was rejected. The adopted source preserves the 264-byte frame, all 19 relocations and the other six functions in this object.

The [regression](../../scripts/verify-150c01dc-impact.py) checks the five recovered stores and the callback pointer at US offset 0x2306EC. The production trail emitter unit test passed. Private raw and fitted MIPS replays each passed 768 cases. The Note 3420 native harness passed at -O0, -O2 and -O3. Forcing slot zero or losing the active head failed at every optimization level. Helpers were simulated.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
