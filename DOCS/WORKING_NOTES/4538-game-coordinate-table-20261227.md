# Game coordinate table

[initializeCoordinateTable](../../conker/src/game/generated_157840.c#L186) (`func_1512ABF8`) now emits all 87 words and 11 relocations directly in the 24-byte frame. All six guards from [Note 2374](2374-game-coordinate-table-initializer-match-20261113.md) are removed.

## Compiler scheduling

Using the globals in the two conditions lets IDO hoist both loads in retail order. It reads the mode once and then the player count once. Initializing the inner index before a do-while loop restores the row-address schedule. The mode comparisons now use the original operand order.

Each of the four groups receives the same four presets. For one through three players, X and Y are halved. Modes 27 and 30 apply a separate three-quarter scale. The first result is truncated to a signed halfword before the second scale. Width and height are copied unchanged. The final call clears a separate 304-byte block.

## Verification

- [Regression](../../scripts/verify-coordinate-table.py) compares the compact and installed objects, resolves the bindings and compares both with the ELF and retail bytes. It checks the input read order and count.
- The independent model passed 56 guest cases and 40 caller-window cases per stream. These exercise the call and delay slot at 0x15005440 with a modeled bzero. They do not cover the full caller, live gameplay or hardware.
- The [native harness](https://github.com/gipson-dev/64CBFD-Tools/commit/3f30e3839f15105c9b9fabae3833d53997836dac) passed 56 cases at each of -O0, -O2 and -O3 and detected six deliberate changes per profile. Both the prior and current mode expressions were tested.

Focused Make preserved the complete 15-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,282 guard rows remain across 986 Game, 57 Init and one Debugger function.
