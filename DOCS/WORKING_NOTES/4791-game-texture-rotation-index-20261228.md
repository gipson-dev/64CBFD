# Game texture rotation index

[rotateActorTextureSection](../../conker/src/game_83300.c#L4560) (func_15062E24) now initializes the actor index inside the coordinate-table check, before initializing the actor pointer. The disabled path never reads the index. Moving initialization into the for header also moved the actor table setup and lost three matches.

The only raw code change since [Note 4394](4394-game-actor-texture-rotation-guards-20261226.md) is an exchange of independent words 22 and 23. IDO copies the category offset into fp before clearing s1. The 96-byte frame and all 11 relocation sites remain intact. Of 103 words, 89 now match directly. The remaining 14 guards cover the table bases, loop constants, page pointer and argument schedule.

## Verification

Run `python3 -B scripts/verify-game-actor-texture-rotation.py` with the repository on PYTHONPATH. It checks both direct words, the remaining substitutions and all linked bytes against the US image.

Private MIPS tests ran 1,008 isolated cases, 224 with the original helper and 32 through the 23-word caller window covering both JALs. Retail, raw and fitted streams agreed on saved registers, memory, ordered accesses, calls and modeled floating-point operations. The tests exercised all dispatcher words and 240 of 250 helper words. Sine and cosine results were controlled. Gameplay and hardware floating-point behavior were not tested.

The SDK32 harness passed 576 cases per profile at -O0, -O2 and -O3. Seven behavioral controls and two incorrect declarations were rejected. The padded object including 88 neighbors and independently linked ELF were byte-identical. Production verified 1,475 objects, 20,292 symbol entries, 132 retained assembly functions and 5,919 exact linked functions. The 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
