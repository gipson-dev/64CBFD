# Game flight height scheduling - 2026-12-31

[updateActorFlightHeight](../../conker/src/game/generated_DE5A0.c#L102)
is the opt-in native name for `func_150B1484`. In mode 14, IDO folds
the jump between calculating travel time and setting vertical velocity.
It moves the division ahead of the player index and offset loads.
The raw object preserves the instruction set, relocation targets and
memory-access order. Words 70 through 72 now match directly.

Compared with [Note 5060](5060-game-flight-height-schedule-20261230.md),
direct matches rose from 140 to 143 of 214. Guards fell from 74 to 71.
The 56-byte frame, 20 relocation sites and four neighboring functions
are unchanged.

The [flight height tests](../../tools/tests/test_game_flight_height.py)
covered 212 words in 336 cases each for retail, previous raw, candidate
raw and fitted code. The callback table still points to 0x150B1484.
Native checks passed at -O0, -O2 and -O3 and rejected four mutations.
External providers were simulated.

All 1,475 production objects, ELF, map, binary and progress CSV stayed
byte-identical to e177d8abb. All 5,919 linked functions match. The
67,108,864-byte US ROM passed SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
