# Game weighted emitter direct

[emitWeightedEvents](../../conker/src/game/weighted_emitter.c#L24) (func_150E8B1C) now emits all 144 words directly in its 200-byte frame. This completes the pair with [Note 4925](4925-game-weighted-event-direct-20261229.md).

The three IDO literals at D_800A1384 bind to offsets 0, 4 and 8. Loading the coefficients from a separate pool restores the retail F22 and F26 allocation at words 47, 52, 87 and 92. Native builds still snapshot the runtime values before any selection callbacks. The pool verifier rejected a one-bit change in each coefficient. The [callback verifier](../../scripts/verify-child-pool.py) checks both weighted emitters and the child pool across the signed low-half boundary.

Tools commit cf5e4465 retains the former four-guard schedule as a separate reference. Its IDO build depends on the original single-line snapshot. The [production comparison](../../tools/tests/test_game_weighted_event_emitter_guard_match.py) checks the direct code, literal addends, linked image and all 28 neighbors. All 75 tests passed across the emitter, child and position writer suites. Private replay of the linked MIPS code passed 384 cases with controlled providers, covering 143 words. Only the break instruction at index 109 was unexecuted.

Only generated_113D60.c.o changed among 1,475 production objects. Two symbol order swaps reproduced all 49 changed ELF bytes in the symbol and string tables. The private and production ELF agreed. The map, linked binary and progress CSV stayed identical. The entire 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The host entry remains unchanged. Live gameplay was not tested.
