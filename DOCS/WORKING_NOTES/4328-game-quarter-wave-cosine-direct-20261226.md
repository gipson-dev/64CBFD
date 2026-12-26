# Byte-angle cosine directly from C

[Note 694](694-game-trigonometric-lookup-match-20261002.md) describes the original five guarded words in func_150489B0. Its native alias is lookupQuarterWaveCosine. Scaling the angle to a byte offset before negation restores the register allocation and instruction order of all 36 words. The four original HI16/LO16 pairs remain intact. The other three raw functions and their relocations are unchanged, including the 12-word sine wrapper. Independent assembly after padding reproduced the original fitted object exactly.

The IDO path uses the four original 32-bit linker addresses. All four quadrants address the same 65 floats starting at D_8009A220. The native path uses only indices 0 through 64 in that table, avoiding out-of-bounds pointer arithmetic or pointer truncation. The phase at 64 produces positive zero and 192 produces negative zero.

Run python3 -B scripts/verify-sine-route-heap.py after linking. The verifier checks the raw compiler output and relocations, compares Game code, Game data and Init code against retail, and runs both cosine and its sine caller for every byte input on both images. Native SDK32 runs both actual C bodies at -O0, -O2 and -O3 using the retail table. Results are compared bitwise. Negative controls at -O2 change the sign at 192 and the sine phase offset. Existing route and heap checks also passed. No live gameplay run.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit passed for 132 slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,436 guard rows remain across 1,207 functions, including 1,146 Game, 59 Init and two Debugger routines.
