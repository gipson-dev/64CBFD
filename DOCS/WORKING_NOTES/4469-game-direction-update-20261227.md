# Direction vertex update matches directly

[updateDirectionVertices](../../conker/src/game/generated_1D4E00.c#L85) (func_151A7A90) now emits all 183 words and 12 relocations directly. This removes the 36 guards introduced in [Note 2427](2427-game-direction-update-guarded-match-20261114.md).

The three vectors are local to the flags & 2 path. The vertex pointer and index enter scope after the cross product. This restores the 104-byte frame with delta, side and cross at sp+60, sp+72 and sp+84. Reading state->count after the vertex writes preserves the reload without a second owner pointer.

## Verification

With tools at a095b53c and a linked US build, run `python3 -B -m unittest -v tools.tests.test_game_direction_update_151a7a90_installed` from the repository root. The test compares the raw and installed code with assembled retail code. Both padding paths passed across four layouts with 12 GNU links.

Guest checks covered all 183 instructions in 657 cases, with 64 coupled child cases, 16 caller windows, 12 alias cases and 191 memory access prefixes. The native test passed 349 cases under six UBSan profiles at -O0, -O2 and -O3 with strict aliasing on and off. All seven negative controls were detected. Helpers are modeled and no gameplay test ran.

The private 23-function object and all 1,475 production object hashes matched the prior build. ELF, map, extracted binary and progress CSV stayed identical. The entire 67,108,864-byte US ROM matched by comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,298 guard rows cover 1,034 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The retention audit still accounts for 132 assembly slots.
