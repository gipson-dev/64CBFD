# Game capture request direct match - 2026-12-28

[queueCaptureRequest](../../conker/src/game/generated_1A11B0.c#L125) (func_151745F0) emits all 39 instructions with the default IDO profile. The slot ends in one zero alignment word. Removed the ten guards from [Note 4730](4730-game-capture-request-20261228.md) and the paired compile with -Wab,-noxbb and -Wo,-loopunroll,0. Only this source file's Make commands changed.

Indexing D_800DD348 directly lets IDO load the stacked arguments before writing the free record. Comparing the end symbol D_800DD3FC with the indexed address in that order recovers the branch operands and both address pairs. Field assignment order, optional nine-word payload copy and full-queue result are preserved.

[Regression](../../scripts/verify-capture-request.py) checks default raw IDO bytes, all four relocation sites and symbols, the fitted object, linked slot and US binary. The relocation tables have different entry order. Both resolve correctly across three additional layouts including signed low-half carry. The test covers all 38 reachable words in 14,336 guest cases. Native -O2 and -O0 each passed 2,048 cases including aliasing and rejected four controls. This tests the leaf ABI directly. Gameplay reachability remains unverified.

Against d44827c0b the other two raw functions retained bytes and relocations. Independent linking and production preserved all 1,475 fitted objects, ELF with 20,292 symbols, map, binary and progress CSV. Verified 812 native names and seven effect definitions. All 5,919 linked functions match with zero drift and 132 assembly entries remain. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
