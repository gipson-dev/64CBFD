# Owner node reset directly from C

[Note 152](152-game-linked-node-reset-match-20260926.md) describes func_1515C158, now named resetOwnerNodeValues in the native alias header. It uses the same two 0x1A0-byte records as [the lookup](4372-game-two-owner-lookup-direct-20261226.md). Each reset list starts at offset 0xC8. The lookup list starts at 0x140. Each visited reset node receives zero at 0x44 and -1 at 0x48.

Indexing two rows derives the end address from D_800DCE50 plus 0x340 bytes. The existing RETAIL_ORDERED_FUNCTIONS option keeps each HI16 paired with its own LO16 in compiler order (0, 12, 4, 8). All 18 linked instructions match without the 13 guards.

Run `python3 -B scripts/verify-game-owner-node-reset.py` under WSL with Unicorn. The retail callback table at 0x8008CB64 points to the reset in its second slot. The guest suite executes the dispatcher func_1516706C with this table and bounds the unrelated first and last callbacks to immediate returns. It checks both complete rows and the node storage, including a separate lookup node, across all 256 subsets of eight reset nodes. Native 32-bit UBSan checks passed the same 256 subsets at each of -O0, -O2 and -O3. No live gameplay was tested.

All ten neighboring functions kept their bytes and relocations. A private full link matched the production ELF byte for byte. The rebuilt object matched the independently padded object and the other 1,474 objects retained their hashes. The ELF, map, binary and progress CSV remained identical. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,891 guard rows remain across 1,170 functions, including 1,112 Game, 57 Init and one Debugger function.
