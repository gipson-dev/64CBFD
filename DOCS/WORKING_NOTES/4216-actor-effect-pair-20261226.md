# Actor effect pair

`emitActorEffectPair` (`func_15070D24`) now compiles directly to all 143 retail words and 22 relocations in a 144-byte frame. This removes four guards on the first two random draws and eliminates the shared random and coordinate union from [Note 2978](2978-game-callback-effect-pair-match-20261211.md).

The first effect submission needs two integer draws and then one floating-point draw. IDO evaluates the arguments in that order and uses SP+0x44 and SP+0x48 for the integer results. C leaves argument evaluation order unspecified. As in the adjacent `emitSelectedActorEffects`, the portable path explicitly sequences the three calls. Both paths use a separate integer position for the second submission.

## Verification

- `scripts/verify-actor-effect-pair.py` compares the unpadded IDO slot and relocations, linked Game text and data and table entry 76. The independent model passed all 1,120 direct cases and 2,048 connected cases per image through `func_15071D38` and `func_1507B884`. The direct comparison includes the entire modeled stack and covers all 143 words.
- The SDK32 body passed 1,113 defined cases at each of -O0, -O2 and -O3. Seven invalid float-to-integer conversions remain guest-only. Negative controls reversing the draw order, changing the range and substituting a coordinate each produced the expected mismatch. Helpers are modeled. Gameplay remains untested.
- The private padded object including both matrix literal providers, all 1,475 production object hashes, ELF, map, extracted image and progress rows were unchanged. The assembly audit retained 132 slots. All 5,919 linked C functions match. The independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,964 of 5,246 direct matches. Across all sections 4,563 of 5,919 (77.09%) match without word guards. The other 1,356 C functions use 93,740 guard rows.
