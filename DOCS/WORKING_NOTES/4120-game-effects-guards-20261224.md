# Five direct Game matches for effects, dependencies and sound

The unguarded count advanced to 4,333 of 5,919 (73.20%). The remaining 96,536 guard rows cover 1,586 C functions. At this denominator 107 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Change |
| --- | ---: | ---: | ---: | --- |
| func_151AFC88 | 135 | 18 | 10 | Set both radial extents before copying the position |
| func_1509CCF4 | 58 | 7 | 2 | Keep the dependency ID and its sentinel unsigned and 16 bits wide |
| func_15147740 | 100 | 12 | 6 | Keep the actor pointer local through the callback checks |
| func_1516A538 | 68 | 3 | 9 | Capture the unsigned variant roll before taking the remainder |
| func_150D5124 | 197 | 11 | 32 | Read the activity byte into a local for sound 0x5B4 |

Run `python3 -B scripts/verify-game-effects-guards.py` to verify the compiler payloads, relocations and 11 guest calls per image. Cases cover duplicate dependencies, timer expiry, callback limits, effect threshold and arguments, radial packet fields and both activity states for sound 0x5B4. External helpers are modeled. The private 32-bit fixture passed at O0, O2 and O3 with trapping undefined behavior checks.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
