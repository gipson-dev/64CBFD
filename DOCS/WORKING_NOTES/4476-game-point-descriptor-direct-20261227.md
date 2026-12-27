# Point effect descriptor matches directly

[initializePointEffect](../../conker/src/game/generated_183640.c#L521) (func_15156D24) now emits all 156 words and 17 relocations directly. This removes the last six guards described in [Note 4358](4358-game-point-descriptor-guards-20261226.md).

Keep each triple of related byte assignments on one line. Under the existing IDO -O2 -g3 profile, the line boundaries determine the order of two constant loads and four byte stores. The assignment order, values, 168-byte stack frame, point copy and random calls are unchanged.

## Verification

Run `python3 -B -m unittest -v tools.tests.test_game_point_descriptor_live` with tools c5f4be17. The test requires zero patch rows, compares the complete raw function and relocations with the production object, and checks linked bytes against retail. It passed 956 guest cases per image, the connected caller and constructor checks, and 933 native cases per profile at -O0, -O2 and -O3. All ten single-field mutations were detected. Gameplay was not tested.

The complete 26-function object matched. All 1,475 production object hashes, ELF, map, binary and progress CSV were unchanged. The six IDO warnings from this translation unit matched the previous source after normalizing line numbers. Existing duplicate Make recipe warnings remain.

The complete 67,108,864-byte US ROM passed byte comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 88,175 guard rows cover 1,023 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift and the assembly audit accounts for 132 retained slots.
