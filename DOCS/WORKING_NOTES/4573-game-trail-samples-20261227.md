# Game trail sample scheduling

[emitTrailSamples](../../conker/src/game/generated_124920.c#L189) (func_150F81BC) now copies the six source coordinates in a local block before computing the displacement. Ending the source pointer's lifetime there recovers the retail load and store order, including the time delta relocation. All 20 scheduling guards are retired.

Sixteen guards remain. Twelve map six IDO float constants to verified retail addresses. Once those addresses are resolved, 245 of the 249 words agree. The four remaining differences adjust the frame from 344 to 336 bytes and move the age step spill from +0x14C to +0x94. This remains a guarded match.

## Verification

- [The regression](../../scripts/verify-trail-samples.py) compiles the current unit and checks both sides of each guard, all 22 relocation sites, the six literal values, the complete fitted slot and the lifetime dispatcher call. The [tools test](../../tools/tests/test_game_trail_samples.py) pins all 16 remaining offsets.
- Raw and retail MIPS ran 128 cases each from the indirect call at 0x15132264 with the callback selected from slot 20. The resulting retail vectors reproduced the archived Note 3244 fixtures. Coverage reached 248 words, missing word 188. The cases include both directions, zero distance, the strict 20-unit threshold, allocation failures and opacity conversion outside the unsigned range.
- SDK32 C passed the same 128 vectors at -O0, -O2 and -O3, rejecting changes to the step size, effect type and age update at every level. Helpers are modeled. The tests do not establish full dispatcher reachability, hardware behavior or gameplay.
- All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. The assembly audit retained 132 entries. All 5,919 linked functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate Make recipe warnings remain.

84,915 guard rows remain across 949 Game, 56 Init and one Debugger function. The compiler-only counts are 4,297 Game, 436 Init and 180 Debugger.
