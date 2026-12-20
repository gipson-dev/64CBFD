# Oriented strip component order - 2026-12-20

Tools commit `56cdf2c3` exercises all five private helper mutations in the compiled `func_1513FAB4` candidate. Against otherwise identical controls, case 1 changes output and helper calls, case 2 changes the return pointer, and cases 3 through 5 change output. This covers those five stack interactions only.

Commit `2e0c392c` scales delta in YZX order and side in ZXY order. The complete translation unit now matches 120 of 336 bound words, up from 96 in [3467](3467-game-oriented-strip-layout-20261220.md). The 152-byte frame, five call offsets, branch targets, 58 neighboring functions and constant pools remain intact.

All four tests in `tools.tests.test_game_oriented_strip_1513fab4_study` passed. Both versions passed all 587 model cases. A separate emulator run found zero differences in 3,456 comparisons. These results leave caller execution, general stack aliasing, padding and full-image validation open.

Keep the source private. The first mismatch is the fresh flag load at word 15 (retail t9, candidate t6). Investigate temporary register lifetimes and the component loads after word 144 before considering adoption. No production credit.
