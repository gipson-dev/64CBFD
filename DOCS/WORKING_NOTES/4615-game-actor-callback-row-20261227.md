# Game actor callback row direct match - 2026-12-27

The Game dispatcher func_15192800 calls selectActorCallbackRow (func_151928B0) at 0x15192814. Actor types 0 through 4 select row zero. Type 0x53 selects row one. All other types return zero without writing the output.

An explicit default assignment restores the shared return path, including the empty default delay slot and the final case branch. IDO now emits all 26 body instructions directly. Two zero words complete the 112-byte slot. The four guards from [Note 349](349-game-type-result-selector-match-20260927.md), including the inserted output store, are gone.

## Verification

Run python3 -B scripts/verify-actor-callback-row.py under WSL with Unicorn and 32-bit compiler support.

- The fresh object has the expected HI16 and LO16 references to .rodata. The existing Make rule binds them to jtbl_800A8160_game. All five R_MIPS_32 entries point to the common case at 0x151928F4 after relocation. The verifier checks the table at ROM 0x24CC20 and the complete function slot at ROM 0x1BFD60 against the ELF.
- The selector passed all 256 type bytes with a sentinel output. The retail dispatcher and class mask helper passed 1,024 combinations of type, class and world with modeled callbacks.
- The 32-bit native selector and caller passed all 256 types at -O0, -O2 and -O3. All three profiles rejected a changed special type and a default output write. No gameplay test ran.
- The caller's raw output stayed identical. The private fitted object and all 1,475 production object hashes were unchanged. Focused Make preserved the ELF, 20,292 symbols, map, binary and progress. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions match without drift and the assembly audit retained 132 entries. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Progress

Compiler-only matches now total 4,935 of 5,919 (83.38%), including 4,318 of 5,246 Game functions (82.31%). The remaining 83,556 guards cover 928 Game, 55 Init and one Debugger function.

Adding explicit defaults alone did not recover the retail lengths of func_15096A68, func_15194FF4 or func_15194BF0. These remain unchanged.
