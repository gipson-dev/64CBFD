# Midpoint subdivision matches directly

[subdivideDirectionVertices](../../conker/src/game/generated_1D4E00.c#L271) (func_151A8340) now emits all 136 words and three relocations directly. This removes the 22 guards from [Note 2428](2428-game-midpoint-subdivision-guarded-match-20261114.md), including the inserted delay-slot no-op.

Scoping the random draw to the three midpoint stores recovers the call schedule and branch displacements in the 120-byte frame. Computing the full noise width once before calculating the midpoint restores operand order for both multiplies. The original left vertex remains live across random draws while each output uses the current array.

## Verification

With tools at 7274f67f and a linked US build, run `python3 -B -m unittest -v tools.tests.test_game_direction_subdivide_151a8340_installed` from the repository root. The test checks all raw instructions and relocations against assembled retail code and the installed object. Both padding paths passed across four layouts with 12 GNU links.

Guest tests visited all 136 words in 1,086 cases, with eight alias cases, 354 access prefixes and 80 coupled parent cases. The first native run missed a negative control that reloaded the anchor after the second draw, when the fixture had switched back to its initial array. The revised control reloads after the first draw. All 546 native cases and seven negative controls passed under six UBSan profiles at -O0, -O2 and -O3 with strict aliasing on and off. Helpers are modeled and no gameplay test ran.

The private 23-function object and all 1,475 production object hashes matched the prior build. ELF, map, extracted binary and progress CSV stayed identical. The entire 67,108,864-byte US ROM matched by comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,276 guard rows cover 1,033 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The retention audit still accounts for 132 assembly slots.
