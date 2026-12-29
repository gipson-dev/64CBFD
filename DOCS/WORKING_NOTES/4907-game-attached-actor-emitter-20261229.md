# Game attached actor emitter

[updateAttachedActorEmitter](../../conker/src/game/generated_E7970.c#L43) (func_150BA55C) emits 154 of 229 words directly, up from 136 in [Note 2553](2553-game-attached-actor-accumulator-guarded-byte-match-20261118.md).

Declaring the two acceleration coefficients and three random values before the origin moves seven local buffers down 20 bytes. The origin, radius, height, acceleration, position, rotation and velocity now have retail offsets relative to the adjusted stack pointer. IDO still allocates 280 bytes against retail's 264. Those addresses are therefore 16 bytes below their retail locations relative to incoming SP. The operation order, 39 raw relocations and five neighboring routines are unchanged.

The [regression](../../scripts/verify-attached-actor-emitter.py) checks callback table entry 82, the 18 direct words, all 75 remaining guards and the linked US code. The private Note 2552 oracle used the new raw buffer addresses. Compiler and retail streams each passed 1,584 cases covering 226 words, including 80 bounded prefixes without a termination claim. The fitted stream equals retail. Both streams passed 192 cases through all 45 dispatcher words. The incorrect callback control failed as expected. Native builds passed 752 cases each at -O0, -O2 and -O3 and rejected 11 mutations.

Keep func_150E4928 unchanged. Moving x and z to the start of the declarations cut the trial guard count from 53 to 34 but moved the previous triangle word from incoming SP minus 32 to minus 40. The minimum-height path can observe that word. Preserve the incoming address in any future trial.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
