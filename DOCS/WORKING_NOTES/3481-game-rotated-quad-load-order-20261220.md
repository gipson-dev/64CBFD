# Rotated quad load order - 2026-12-20

Tools `1a7f431d` adds [the quad study](../../tools/tests/test_game_quad_15166268_study.py) for `func_15166268` in `generated_193430.c`. The trial reads x, y, radius and z on one line. With retail IDO -O2 -g3 this recovers the halfword load order at words 17 and 18. Splitting the loads onto separate lines lost both words in the full translation unit.

The study compiles the unchanged owner and a private copy with the stub replaced. Other function bodies and their relocations agree. Binding the two angle helpers and vertex buffer selector gives 281/404 exact words, up from 279. The frame is 224 bytes. The only difference in the first 200 words is word 107. Words 357 through 403 match. The other 122 differences are in words 200 through 356.

Run `python3 -B -m unittest tools.tests.test_game_quad_15166268_study.QuadLayout.test_owner` with IDO under Linux, then `python -B -m unittest tools.tests.test_game_quad_15166268_study.QuadLayout.test_z_guest` with Unicorn sharing the build directory. Both passed. The guest check used the original angle routines and table, comparing the display list, 168-byte record and call trace across 4,096 mixed cases and all 65,536 byte angle pairs. It also checked the stack, return pointer, fade and vertex address.

Next investigate the trig spills at sp+120 and sp+124 and the counted loop. Retail loads both coefficients before the loop. Volatile locals in the trial force repeated loads. Changing the vertex initializer order in 960 trials did not recover the initial zero transfer at word 200. The C draft remains experimental with no production credit.
