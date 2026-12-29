# Game actor axis clamp

[updateActorAxisResponse](../../conker/src/game_77AD0.c#L2773) (func_150511E8) now emits 132 of 220 words directly, up from 129 in [Note 3323](3323-game-actor-axis-response-match-20261218.md).

Set the local clamped flag before assigning the signed Z limit. IDO now loads the constant into the retail floating-point register at words 114, 119 and 125. Twelve other guarded instructions change register operands. No additional offsets require guards. Both compiler profiles preserve the 112-byte frame, all relocation sites and the other 57 functions in the owner.

The [regression](../../scripts/verify-actor-axis-response.py) checks the linked call and delay slot at 0x150592A8, all 88 remaining guard offsets and words, the fitted body and the linked US bytes. Native checks passed 4,096 cases at each of -O0 and -O2. The private Note 3323 guest harness compared raw, fitted and retail execution with simulated helpers across 4,096 cases. It reached 214 words. Indices 102 through 104, 125, 143 and 160 were unvisited, so the recovered word at 125 has static coverage only.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
