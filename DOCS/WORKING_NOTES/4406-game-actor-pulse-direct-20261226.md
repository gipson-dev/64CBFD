# Actor pulse matrix direct match

applyActorPulseMatrix (func_1512D070) now emits all 114 instructions and 26 relocation sites directly from C in generated_159940.c. The 184-byte frame and both matrix locations remain unchanged. This removes the two floating multiply operand guards from Note 2825.

After each trig call, load the current amplitude from actor offset 0x7DC. The first diagonal adds the doubled sine product to the doubled amplitude, then adds one. The second diagonal uses the amplitude reloaded after the cosine call. This preserves the original grouping and observes changes made during the calls.

## Verification

Run python3 -B scripts/verify-game-actor-pulse.py under WSL. The verifier compiles the full owner using the Make recipe and compares the raw and production slots with retail. The tools fixtures accept current inputs separately from the historical packet. The native extractor now finds the end of the pulse definition even when another declaration precedes it.

- Each of retail, raw IDO and linked code passed 1,156 guest cases covering all 114 words. The 72 connected cases per stream ran the original spring, matrix identity, trig and fixed matrix conversion routines.
- The three call sites in func_1512C490 passed 36 window executions in total. The guest fault tests compared 234 executions across the three streams.
- Native SDK32 passed 1,084 cases each at -O0, -O2 and -O3 with strict aliasing and UBSan. Six deliberate mutations were rejected.
- The tests use finite inputs and model matrix concatenation. They do not cover the complete parent or live gameplay.

The independent object including its five neighbors and the private ELF were byte-identical to the baseline. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,345 remaining guards cover 1,090 Game, 57 Init and one Debugger function.
