# Game weighted event direct

[emitWeightedEventChildren](../../conker/src/game/weighted_event.c#L25) (func_150E9178) now matches all 153 words directly. Giving the four constants their own compilation unit and assigning the two child coefficients inline lets IDO recover the 240-byte frame, register assignments and address schedule. The native path retains the four runtime reads before the loop so callback mutations still exercise the original snapshot behavior.

The [pool verifier](../../scripts/verify-game-math-pools.py) checks 47c34ff3, 3ea0c5eb, 3e45e0b5 and 49ef4200 at D_800A13B8 with addends 0, 4, 8 and 12. Independent one-bit changes to each constant were rejected. The adjacent child emission pool and all 28 fitted neighbors were preserved.

Tools commit 28bef2a8 keeps the earlier 14-guard version as an isolated comparison for the runtime coefficient path. The [owner test](../../tools/tests/test_game_extended_weighted_emitter_guard_match.py) verifies zero production guards, unchanged raw instructions through fitting, equivalent relocation targets and the complete linked slot. The position writer fixture now instruments the current angle parameter and includes the size_t definition. All 53 tests across the two weighted emitters, extended child, guard comparison and descriptor position writer passed.

Private MIPS replay exercised 384 cases with controlled providers, including strict distance and accumulator boundaries, multihop weights, allocation failure and unsigned duration residues. It reached 152 of 153 words. The remaining word at index 117 is a break instruction. Live gameplay was not tested.

Only generated_113D60.c.o changed among 1,475 objects. Three symbol order rotations reproduced all 125 changed ELF bytes in symbol and string tables. The private and production ELF agreed. The map, linked binary and progress CSV remained identical. All 67,108,864 US ROM bytes matched with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The host entry remains unchanged.
