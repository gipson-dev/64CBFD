# Note 3391 - Floor impact and fragment spawning

## Recovery

The last placeholder in `conker/src/game/generated_1B81D0.c` now implements the callback recorded at ROM 0x22E3DC beside `func_1518B1AC` and `func_1518B1D8`. No direct JAL was found.

The callback returns one while the source is at or above the stored floor. Below it, the callback emits four to seven randomized fragments, copies the floor height to each successfully created child, submits a final effect and returns zero. Resource 4 selects palette 1. Resource 5 and the default select palette 0.

## Verification

The 291-word slot at ROM [0x1B81D0, 0x1B865C) matches all 1,164 bytes. IDO emitted 278 words directly. Eight guarded words reorder independent descriptor initialization operations, including a relocated address load. Five preserve the retail branch-likely and return delay slots. The raw version returns the same boolean through a shared register move. The remaining owner text and relocations are unchanged.

Tools commit `6dd05611` covers 144 cases each for the linked and raw return schedules. The tests check height comparisons, RNG and trigonometric call order, fragment arguments and velocities, null child handling, palette selection and capped intensity. Native 32-bit builds at -O0 and -O2 each passed the same 144 cases. Helpers were modeled. Live gameplay and hardware remain untested.

Isolated and production Make builds reproduced predicted ELF `208560bba27c9486536bbc0af537f20e111c2a2aec476fe7b5f50a219baa84f5`. Thirteen symbol entries changed order. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were preserved.

Total 5,344 / 5,514 (96.92%). Game 4,671 / 4,841 (96.49%). All 170 remaining differences are in Game.
