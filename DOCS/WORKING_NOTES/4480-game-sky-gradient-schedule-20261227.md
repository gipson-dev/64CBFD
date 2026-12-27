# Scene sky gradient scheduling

[initializeSceneSky](../../conker/src/game_2DF70.c#L37) (func_15000AD0) now emits 484 of 612 words without guards, up from 456 in [Note 3985](3985-game-sky-setup-20261224.md). Splitting independent RGB channel assignments across source lines recovered 28 retail words. The C file compares equal to its predecessor after splitting on whitespace. The frame remains 136 bytes and all 72 relocations stayed in place.

Keep the three non-default final RGB endpoints grouped. Splitting all of them in the trial changed five additional words away from retail. The 128 retained guards cover the table bindings, remaining channel and vertex scheduling, register choices and final flag update.

## Verification

Run `python3 -B scripts/verify-15000ad0-sky.py`. The default source check now verifies every unguarded word against the prepared image and caps the function at 128 guards. All 39 destinations across the three jump tables matched. All 396 guest comparisons passed across scenes -1 through 64 and six configurations, including 1,080 resource warmups in total. The private Note 3985 native harness passed at -O0 and -O2 and rejected changes to both the first gradient endpoint and the resource loop bound. Helpers were modeled. Rendering was not tested.

The full 26-function object and all 1,475 production object hashes matched. ELF, map, binary and progress CSV stayed identical. Existing pointer conversion and duplicate Make recipe warnings remain. The complete 67,108,864-byte US ROM passed byte comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 88,065 guard rows cover 1,021 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift and the assembly audit retains 132 slots.
