# Game flight height schedule

The [flight height callback](../../conker/src/game/generated_DE5A0.c#L99) emits 140 of 214 words directly, up from 111. IDO folds the new boundary before the mode 14 travel time calculation. The remaining 74 guards handle instruction scheduling, register choices and branch layout. The 56-byte frame and callback entry at 0x80086038 are unchanged. See [Note 3289](3289-game-flight-height-match-20261218.md) for the motion model.

## Verification

- The [flight height tests](../../tools/tests/test_game_flight_height.py) ran 336 cases each on retail, raw and fitted instructions. Each stream covered 212 of 214 words. The native heading test double now uses the void return type declared and defined in [game_77AD0.c](../../conker/src/game_77AD0.c). Three calls per profile passed at -O0, -O2 and -O3. All four deliberate mutations failed as expected. External helpers were simulated.
- GNU links of both raw and fitted objects agreed with independent relocation predictions at five address layouts, covering 20 bindings and signed low-half carry. All four other raw functions were unchanged. The complete fitted object and private ELF matched the baseline.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

All 29 retired rows modified compiler output. Guard-free coverage stays at 5,086 of 5,919. No assembly or host code changed.
