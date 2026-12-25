# Random actor targets and reverse velocity bursts

The unguarded count advanced to 4,372 of 5,919 (73.86%). The remaining 96,093 guard rows cover 1,547 C functions. At this denominator 68 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1514BC08 | 126 | 20 | 4 | smoothRandomActorTargets |
| func_151A7610 | 108 | 14 | 8 | emitReverseVelocityBurst |

Both direct callers of func_1514BC08 pass actor + 0x110 as the target state. Sampling directly in each product restores operand order. Tools commit c5bd8ce3 updates only this raw body hash. The other 35 functions, relocations and 112 literal bytes passed the existing check.

The burst retains a single random speed draw. IDO folds the X and Y expressions and the saved Z speed into one register ($f2). The names in conker/include/cbfd_function_names.h describe observed behavior. Retail symbols are unchanged.

Run python3 -B scripts/verify-random-actor-effects.py for 234 words, 34 relocations and four guest cases per image. The tests cover the timer boundary, both branch outcomes, velocity, draw sequence and outgoing arguments with modeled helpers. Run python3 -B scripts/verify-native-random-actor-effects.py for 32-bit native tests at O0, O2 and O3 with trapping undefined behavior checks.

func_15103E40 remains guarded. Explicitly staging its integer draws changed the compiler schedule. Combining independent random calls in the same argument list would leave evaluation order unspecified.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
