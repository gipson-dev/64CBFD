# Game actor texture and palette frame

[updateActorTexturesAndPalettes](../../conker/src/game_83300.c#L4228) (func_15061B4C) scans 25 actors, shares texture updates by type and advances individual animations. The two callers and the tested frame domains are documented in [Note 3567](3567-game-actor-visuals-match-20261220.md).

The palette loop now has its own index. The mapped frame and fade weight have function scope. For type 0x4B the code reads the cycle frame before resetting the shared timer. For type 0x8A it multiplies the frame step by -40. IDO now emits the 184-byte frame and the retail locations of the update flags, palette rates, weights and fade value.

This recovers 40 words. Of 554 words, 520 now match directly. The remaining 34 guards cover three initial address instructions, one addition, the palette branch and delay slots, and two frame constants.

## Verification

Run `python3 -B -m unittest tools.tests.test_game_actor_visuals_15061b4c` from the repository root. The test uses the Make preprocessing and compiler commands and checks the 34 remaining offsets. It checks the two caller sites and compares all linked words to the US image.

The 256-case replay covered raw MIPS and retail. Native 32-bit builds at -O0, -O2 and -O3 reproduced the traces. Three mutations covered shared updates, fade and the end of the scan. Helper calls were intercepted. Live graphics and hardware were not tested.

The entire fitted object including 88 neighbors and the independently linked ELF stayed byte-identical. Production verified 1,475 objects, 20,292 symbol entries, 132 retained assembly functions and 5,919 linked matches. The 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
