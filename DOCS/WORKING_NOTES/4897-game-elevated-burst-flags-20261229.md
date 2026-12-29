# Game elevated burst flags

[emitElevatedBurst](../../conker/src/game/generated_1F4650.c#L931) (func_151C9740) now emits 201 of 224 words directly, up from 197 in [Note 4607](4607-game-elevated-burst-20261227.md). It retains 23 guards.

Initialize the local hit flag before loading the actor position. Test alternate directly because the comparison assigns only zero or one. This removes the signed cast and lets IDO schedule the flag branch closer to retail. Six previously matching words now differ at indices 10 through 14 and 17, while ten others now match. The 152-byte frame, 18 relocation sites and 43 other raw functions are unchanged.

[verify-elevated-burst.py](../../scripts/verify-elevated-burst.py) checked both call sites, all 23 guard offsets and their expected and replacement words. Raw and retail execution agreed on 128 traces covering 220 words with simulated helpers. Native checks passed at -O0, -O2 and -O3, and the harness rejected eight mutations at -O2.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
