# Dependency activation until stable directly from C

[Note 544](544-game-state-three-convergence-scan-match-20260930.md) covered the guarded version of func_1509CDDC. Its native alias is activateDependencyClosure. Scene startup passes the resource from sp + 0x28 in the delay slot at 0x151E3134.

The first call activates the resource's listed dependencies. Each subsequent pass checks all 204 state bytes in ascending order, processing entries whose value is 3. A newly activated entry can precede the current index, so the loop repeats until a pass adds no dependencies. Direct indexing removes the extra saved pointer and three instructions from the compiler output. All 34 words and four relocation sites now match without the 18 guards.

Run `python3 -B scripts/verify-game-dependency-closure.py` under WSL with Unicorn. The test runs the retail scene call and delay slot through a KSEG0 alias, the activation scan and the linked helpers with empty secondary callback lists. The 411 cases compare final states and activation bits to an independent traversal. Cases include cycles, repeated dependencies and preactivated entries. Native UBSan checks use a controlled activator and verify the full call order for 204 descending chains each at -O0, -O2 and -O3. This covers the call window without exercising full scene startup or live gameplay.

All 18 neighbors kept their code and relocations. Independent padding reproduced the original object. Focused Make preserved all 1,475 object hashes, the ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,940 guard rows remain across 1,174 functions, including 1,116 Game, 57 Init and one Debugger function.
