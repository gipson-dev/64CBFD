# Game actor boundary loader direct match - 2026-12-27

[func_150163D0](../../conker/src/game/generated_43880.c) now compiles directly as loadActorBoundaryGroups. The loader shares [ActorBoundaryGroup](../../conker/include/game/actor_boundary.h) with func_15055E50. Each eight-byte group holds an offset, count and ID. On a positive signed helper result, the first loop counts the null terminator and the second relocates only the preceding offsets. A nonpositive result clears the global pointer.

Separating the index increment from the count update restores the retail schedule. All 75 instructions and three relocations match with a 40-byte frame. The final alignment word completes the 76-word slot at ROM 0x43880. All 52 substitution guards are removed.

## Verification

Run [verify-actor-boundary-loader.py](../../scripts/verify-actor-boundary-loader.py) under the project WSL environment.

- Fresh IDO output matched the production body and relocations. The entire linked slot matched the US binary and four alternate GNU links matched independent relocation calculations.
- The MIPS harness passed 195 loader cases covering 74 words and 195 cases through the call window at 0x15007F60 through 0x15007F6C in func_15007B3C. The helper was modeled. The full caller and live gameplay remain untested.
- Each 32-bit UBSan profile (-O0, -O2, -O3) passed 65 cases and rejected mutations to the terminator bound, success condition and helper argument.
- Focused Make rebuilt the loader and consumer. All 1,475 object hashes, ELF bytes, 20,292 symbols, map, binary and progress stayed unchanged. Existing Make recipe and consumer pointer conversion warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Progress

Compiler-only matches total 4,938 of 5,919 (83.43%), including 4,321 of 5,246 Game functions (82.37%). The remaining 83,470 guards cover 925 Game, 55 Init and one Debugger function.
