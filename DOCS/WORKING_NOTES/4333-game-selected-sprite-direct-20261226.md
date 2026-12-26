# Selected position sprite directly from C

[Note 2146](2146-game-selected-vertex-sprite-and-initializer-match-20261107.md) recorded ten guards on func_1518C57C. The native alias is spawnSelectedPositionSprite. Indexing the five-float rows with a signed selector restores both address additions. Assigning the random duration to remaining before copying it to lifetime restores the descriptor store order. Casting the fifth argument at both height assignments lets IDO share the conversion and use the retail spill at SP+0x2C.

All 72 instructions and three call relocations now match. The eight other raw functions keep their words and relative relocations. Independent padding with the Make recipe's jtbl_800A7410 option reproduced the full object. The existing PairVec offset array warning at line 244 appeared on both builds. [Note 4116](4116-game-guard-batch-20261224.md) removed all 14 guards from the separate vertex initializer.

Run python3 -B scripts/verify-game-selected-sprite.py after linking. All 568 guest cases passed against retail, the linked ELF and independently rebound fitted objects. The 19-word dispatch window in func_15148BA4 passed 12 cases through D_8008A430[2]. The SDK32 tests passed 448 callback and 200 helper cases per profile across three profiles and rejected all 19 negative controls. Allocation and copying use bounded test providers. No complete parent or gameplay run.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,411 guard rows remain across 1,202 functions, including 1,141 Game, 59 Init and two Debugger routines.
