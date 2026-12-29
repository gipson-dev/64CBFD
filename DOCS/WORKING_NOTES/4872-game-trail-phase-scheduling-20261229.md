# Game trail phase scheduling

[sampleOwnerMotionTrail](../../conker/src/game/generated_1E73B0.c#L1005) (func_151BC794) copies the starting phase before copying the previous position. It computes the remaining distance after the three position increments, just before scaling it into the phase increment. This removes two scheduling differences under the existing IDO profile. The [verifier](../../scripts/verify-trail-sampler.py) checks the new compiler output and the remaining 27 guarded offsets across 191 words.

The guest comparison passed 128 cases. A 32-bit native harness compared the old and new return values, actor, trail state and ring buffer across 128 inputs at each of -O0, -O2 and -O3. Three trail sampler unit tests passed.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
