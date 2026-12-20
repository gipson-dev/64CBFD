# Native quad record stride and coordinate truncation - 2026-12-20

Tools `87eda912` corrects the experimental [quad C declaration](../../tools/tests/test_game_quad_15166268_study.py). Both constructors allocate 0xA8 bytes. IDO emitted a 168-byte sizeof probe for the old declaration, while i386 GCC reported 164. Naming the six trailing bytes after yaw keeps the stride at 168 on both compilers. Rotated coordinates now truncate to s32 before narrowing to s16, following the retail trunc.w.s and sh sequence. The IDO body hash stayed unchanged.

Run `python3 -B -m unittest tools.tests.test_game_quad_15166268_study.QuadLayout.test_native` on Linux with i386 execution support. The native harness uses the SDK graphics macros and a quarter-wave lookup over the original 65 floats. It converts endianness for the consumed halfwords, vertex coordinates and packet words and rebases the emitted vertex pointer. The cursor must advance by five commands for live records and zero for expired records.

Both -O0 and -O2 with float-cast overflow trapping reproduced the retail digest over 69,632 cases, each containing 64 display-list bytes and the complete 168-byte record. SHA-256 over 16,154,624 bytes was `fa5058f4d80416d1ddb590d3531d5ae8874c9c1168e091074302f84bff77500d`. The guest test independently recomputed this from the original MIPS body. Separate mutations of step decay, directed height, pitch selection and the second triangle each failed the native comparison.

The owner, direct guest and [dispatcher](3483-game-quad-callback-dispatch-20261220.md) checks passed again. The 404-word candidate still has 119 differences, including the loop coefficient reloads. Production and its counts are unchanged.
