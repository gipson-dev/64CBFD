# Actor motion scale matches directly from C

[Note 035](035-game-motion-scale-register-match-20260925.md) recorded five register guards for func_1505841C, now named updateActorMotionScale. The routine computes the animation rate from the actor's mode and speed, applies clip-specific overrides and calls func_1505E650. It rereads mode after the call. For mode 0xFF, a nonnegative timer reduces the motion scale using a 32768-unit range.

Scaling the denominator before dividing lets IDO use the original quotient and denominator registers. Reading the first word of the active 16-word timer row recovers the original index register. This agrees with the table stride in init_B1B0.c and the scale calculation in generated_AC030.c. The compiler and padded function agree at all 117 words and 13 relocations, with the original 40-byte frame and no guards.

Run python3 -B scripts/verify-game-actor-motion-scale.py under WSL with Unicorn. The verifier checks fresh IDO output, retail bytes and caller windows at 0x15056C50 and 0x15058318. Across 2,048 cases it compares clip arguments and the resulting motion value against 32-bit native C with trapping UBSan at -O0, -O2 and -O3. Controls changing the denominator, timer stride and zero boundary all failed as expected. The clip helper is simulated, including mode changes on return. Live gameplay was not tested.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,787 guard rows remain across 1,168 functions, including 1,110 Game, 57 Init and one Debugger function.
