# Shared resource release relocation order

[Note 3310](3310-game-shared-resources-match-20261218.md) describes func_15084558, now named releaseUnsharedActorResources. The original C retains the owner ID and list across its first callback, checks other actors for shared allocations, and clears aliases across the 187 primary entries. Its 273-word compiler body and 144-byte frame are unchanged.

Tools revision a81b0d37 maps each input relocation to its output offset by accounting for earlier word insertions and omissions. It emits the mapped directives in compiler order, preserving HI16 and LO16 pairs. Edits to a relocated word or its symbol remain prohibited in this mode. A regression test moves a NOP across an out-of-order pair at a signed low-half boundary.

This removes twelve guards binding D_800D1588 plus 4, 8, 12 and 748 to interior labels. The remaining eleven guards schedule secondary release and adjust branches. The inserted delay NOP after offset 0x368 moves twelve later relocation sites by one word. All 40 sites were checked against the compiler object.

Run python3 -B scripts/verify-game-shared-resource-release.py under WSL with Unicorn. GNU links matched the original assembly across nine layouts including four signed carry boundaries. The caller window at 0x15060F6C exercised retail, raw and padded streams in 512 cases each. The callback arguments and table snapshots matched the historical digest, also reproduced by the 32-bit GCC test. Helpers were simulated. No gameplay or hardware tests were run.

All 30 neighboring functions retained their code and relocations. Production matched the independently padded object and private link. The other 1,474 objects retained their hashes. Five of 20,292 symbol entries changed position. The symbol and string inventories were identical, including all symbol addresses, sizes and bindings. Every ELF byte outside those tables matched. The map, binary and progress CSV stayed identical. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,802 guard rows remain across 1,170 functions, including 1,112 Game, 57 Init and one Debugger function.
