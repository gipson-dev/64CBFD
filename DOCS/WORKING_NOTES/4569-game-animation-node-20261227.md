# Game actor animation node factory

[createActorAnimationNode](../../conker/src/game/generated_5D2C0.c#L482) (func_15030AF4) now matches all 152 words directly from IDO. The factory keeps its 13 arguments, 48-byte frame and 13 relocation sites. All 47 former guards were removed.

Grouping the index with the kind, moving the extra byte ahead of the zero fills and restoring the selector, slot, mode and joint assignment order recovered the retail schedule. The three halfword reads from the caller remain in sequence. The optional second allocation, duplicate checks and failure cleanup are unchanged.

## Verification

- The [factory regression](../../scripts/verify-animation-node.py) compares the raw compiler object, fitted object, linked ELF and retail bytes. Nine GNU links cover three layouts and 288 cases with independent callback addresses and signed low-half carries.
- The guest model exercised 18,480 cases and visited 151 of 152 instructions. Word 130 is an unreachable duplicate store. An additional 15 alias and boundary cases cover overlapping inputs and null paths. Comparisons include 948 interrupted access pairs.
- The original 89-word caller ran 64 cases with eight ROM descriptors and 1,049 interrupted access pairs. The 113-word action routine ran 2,048 cases across all 256 action bytes. Allocation, initialization, cleanup and external action services are modeled. The historical fixture assumed two zero-return stubs that no longer describe the linked code.
- Native 32-bit C passed 264,192 cases each at -O0, -O2 and -O3 with fresh disjoint allocations. The harness detected both an incorrectly narrowed mode and a zero-duration mutation. No gameplay or hardware testing was performed.
- All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. The assembly audit retained 132 entries. All 5,919 linked functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate Make recipe warnings remain.

85,007 guard rows remain across 950 Game, 56 Init and one Debugger function. The compiler-only counts are 4,296 Game, 436 Init and 180 Debugger.
