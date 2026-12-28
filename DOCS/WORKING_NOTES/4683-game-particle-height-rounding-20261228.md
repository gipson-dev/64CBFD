# Game particle height rounding - 2026-12-28

[updateParticleFadeAndHeight](../../conker/src/game/generated_1A20A0.c#L721) (func_15176B84) now emits all 155 words and 24 relocation sites directly from C. The 32-byte frame and four callback registrations are unchanged. All 32 matching guards were removed.

## Height conversion

The unsigned remainder uses the signed halfword range read after the random callback. IDO converts it to float by first rounding the signed interpretation and then adding 2^32 for a negative intermediate. The host branch keeps those two operations explicit. For 0x80000081 the retail result before adding the source height is 2147483648. A direct native cast produces 2147483904. See [Note 2449](2449-game-particle-state-dispatcher-guarded-match-20261114.md).

## Verification

- Tools revision 35541edc adds `python3 -B -m unittest tools.tests.test_game_particle_height_rounding`. This compiles the installed source with the Make recipe and compares raw text and bindings to the fitted object and bound instructions to retail.
- The guest model passed 841 cases including 16 zero-divisor prefixes, plus 128 dispatcher cases across all four registry slots. The native 32-bit tests passed 597 cases each at -O0, -O2 and -O3. Each profile rejected five controls including the incorrect single-rounding cast. No gameplay test was run.
- All 760 native aliases are distinct. Existing duplicate Make recipe warnings, the sqrtf intrinsic warning and a native return warning in func_1519E8F8 remain.
- Compared with 23127827d, all eight other raw functions in the owner kept their bytes and relocations. Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV.
- All 5,919 linked functions match with zero drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
