# Actor texture rotation frame recovery

`func_15062E24` (`rotateActorTextureSection`) now reads the coordinate table directly and uses a local macro for the active vertex page. Removing the two pointer locals restores the 96-byte retail frame and all incoming argument offsets. The category gate still runs once. The page and coordinate table are read again for each dispatch so helper mutations remain visible. Both spans stay 32-bit when doubled.

The 24 guards in [Note 2757](2757-game-actor-texture-rotation-dispatcher-guarded-byte-match-20261129.md) drop to 16. Fourteen frame and argument adjustments disappear. Six words now compensate for the vertex-page registers and argument setup order. Ten original scheduling and register differences remain, including the two table low relocations. The function still counts as guarded.

Run `python3 -B scripts/verify-game-actor-texture-rotation.py` under WSL to check fresh IDO output, the frame, all 16 register and scheduling changes, 11 relocations and the 103 linked words against retail.

Separate private tests adapted the Note 2757 reference harness to the current source and equal frames. Each of retail, raw and padded MIPS ran 1,008 isolated cases, 224 with the original texture helper and 32 through the original 23-word caller window containing both JAL sites. All dispatcher instructions executed. Checks covered public state, access order, saved registers, helper observations and modeled floating-point operations. Scratch registers can differ. The helper used controlled sine and cosine results. Neither full gameplay nor hardware floating-point behavior was tested.

SDK32 tests passed 576 cases at each of -O0, -O2 and -O3. All seven behavioral controls failed as expected. The compiler rejected two incorrect ABI variants.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,620 guard rows remain across 1,163 functions, including 1,105 Game, 57 Init and one Debugger function.
