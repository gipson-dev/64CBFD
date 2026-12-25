# Elapsed time display, overlay pulse and actor effects

The unguarded count advanced to 4,375 of 5,919 (73.91%). The remaining 96,074 guard rows cover 1,544 C functions. At this denominator 65 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_150916B4 | 142 | 18 | 13 | drawElapsedTimeFields |
| func_1517F7B4 | 24 | 8 | 5 | advanceOverlayPulseTimer |
| func_150C3994 | 237 | 14 | 1 | updateActorState19And20Effects |

The elapsed time renderer keeps a common row for all three fields and applies the two-digit minute shift in the first draw. The overlay update saturates the remaining ticks at zero and advances the pulse on the last active frame. The actor effect reads vertical speed after the state-20 helpers. The field at offset 0x20 is y_velocity in struct127.

The inferred aliases in conker/include/cbfd_function_names.h preserve retail address symbols. The timer is called by the score overlay and generated_20AE20. The overlay update is called in game_45B80. No direct C caller for the actor effect was found. Its existing signature is unchanged.

Run python3 -B scripts/verify-timer-pulse-actor.py to check 403 raw words, 40 relocations and 13 guest cases per image. Coverage includes negative and capped times, minute alignment, pulse wrap, timer exhaustion, sound thresholds, both initial effect paths and the exit transition. External helpers are modeled. Run python3 -B scripts/verify-native-timer-pulse-actor.py for native 32-bit checks at O0, O2 and O3 with trapping undefined behavior checks.

The unused argument to func_1507B884 remains in place because the callback takes an opcode. Removing it would change the interface.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
