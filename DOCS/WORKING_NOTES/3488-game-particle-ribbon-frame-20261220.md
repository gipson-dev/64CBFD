# Particle ribbon frame and length - 2026-12-20

Tools `cbb85faa` improves the [selector 7 study](../../tools/tests/test_game_ribbon_150b4710_study.py) from 119 to 220 matching words. IDO now emits 596 words with the retail 288-byte frame. Both position copies use the retail stack offsets of 256 and 268. The renderer wraps the index before deriving the next sample pointer. No guards or production changes were made.

A 219-word trial passed the length check but placed the sync byte at sp+197. The helper argument check caught the difference. Putting the alpha pair ahead of the sync byte restored sp+193 and kept the phase spill at sp+199. The owner test now checks the frame, both offsets and the sync store. The owner and neighbor checks passed with both local tools imports. The [previous reproduction commands](3487-game-particle-ribbon-recovery-20261220.md) still apply.

All 256 Unicorn dispatcher comparisons passed. The separate MIPS interpreter reached 595 of 596 words in each body and compared ordered public writes, helper arguments and saved registers. Retail word 183 remains unreachable. Native32 GCC at -O0, -O2 and -O3 passed the same 256 cases and rejected five negative controls. Helpers were simulated.

## Remaining work

The equal length hides a different register lifetime. The first width read through `entries[index].extent` introduces an address addition at word 275. Retail reads through a3 and instead copies the previous alpha from a0 to v0 at 286. The first 153 words now have the same instruction mnemonic counts, but the material address is still prepared later than retail. The second normal branches are at 404 and 408 against 405 and 409. Continue with the first extent pointer and alpha lifetime together. There are still 376 different words.
