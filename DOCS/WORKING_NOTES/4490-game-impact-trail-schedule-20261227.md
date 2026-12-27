# Impact burst and trail setup

[emitImpactBurstAndTrails](../../conker/src/game/generated_DDB60.c#L75) (func_150B06B0) now emits 209 of 236 words directly, up from 202 in the previous build. All 47 relocations occur at retail offsets. The 320-byte frame remains unchanged. See [Note 3272](3272-game-impact-effect-match-20261218.md) for the effect paths.

Initializing selector zero before copying the origin and clearing the request before setting the second value gives IDO the retail schedule at +0x2A4 through +0x2F8. Both stores follow the ordinary burst and precede the first trail submission. The second submission still uses selector one. The raised burst path is unchanged.

## Verification

- Run `python3 -B scripts/verify-150c01dc-impact.py` to check six effect builders. The test compares raw and padded instructions with their relocation bindings, checks the remaining 27 guards and compares the bound result with US text. The call at 0x15194E90 also matched in the production ELF and reference.
- Run `python3 -B -m unittest tools.tests.test_game_impact_effect`. Tools revision f5d087c9 corrects the mock channel to u32 per angular_trail.h. Private checks ran 128 cases each on raw and padded code, covering all 236 instructions, plus 128 cases each at -O0, -O2 and -O3 with six negative controls. No gameplay test was performed.
- The six-function object and all 1,475 production object hashes matched the previous build. ELF, map, binary and progress CSV were unchanged. All 132 assembly slots were retained. The complete 67,108,864-byte US ROM matched with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe and generated_DC6B0.c pointer warnings remain.

There are 87,870 guard rows across 1,018 Game, 57 Init and one Debugger function.
