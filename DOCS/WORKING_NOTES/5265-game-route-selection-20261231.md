# Route destination offset - 2026-12-31

[selectActorRouteDestination](../../conker/src/game_A28B0.c#L781)
(func_15077508) reuses the candidate score temporary for the Z delta
after selection. Naming the squared distance keeps the 136-byte frame.
The X delta now uses f14 and spills at SP + 0x48 across the random draw.
Words 179, 181, 192 and 201 match directly. Six remaining guards changed
their expected inputs. The compiler matches 167 of 250 words directly.

## Verification

- [Route scheduling test](../../tools/tests/test_game_route_selection_match.py)
  checked the dispatch pointer, all 21 compact relocation sites and the
  linked slot. Raw and retail MIPS executions agreed across 864 cases.
  The cases covered 246 of 250 retail words.
- [Native verifier](../../scripts/verify-route-selection.py) exercised
  scoring, previous-node exclusion, position lookup failure, the unit
  distance boundary and lateral movement. All 144 cases passed and three
  mutations failed at each of -O0, -O2 and -O3.
- All 209 neighboring functions retained compact code and bindings.
  The fitted object was byte-identical. Production preserved all 1,475
  objects, the ELF, map, binary and progress CSV. All 5,919 converted
  functions matched without drift.
- The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
