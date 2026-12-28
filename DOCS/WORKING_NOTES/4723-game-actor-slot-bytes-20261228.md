# Game actor slot bytes - 2026-12-28

[updateActorSlotBytes](../../conker/src/game/generated_58F80.c#L1518) (func_1502EEF4) now matches all 74 words and six relocations directly. The old table changed 27 words and checked 47 unchanged words. All 74 rows are gone.

Both lookups now use the same unsigned slot and 0x32C stride. The classifier still receives the signed slot and can mutate the byte before the update. The final callback receives the actor base after the two-byte loop. Make selects the IDO -Wo,-nordstore output only for this function. Comparing default compilations against 7cdb12eb8 showed unchanged code and relocations for the other 37 routines.

Run python3 -B scripts/verify-actor-slot-bytes.py from the repository root. The guest tests passed 7,664 cases covering 73 reachable words, 450 fault prefixes, 3,840 connected callee cases and 160 dispatcher cases. The 32-bit native test passed 239,616 cases per profile at -O0, -O2 and -O3 with trapping UBSan. Both altered gate and state controls failed as expected. The naming check verified 800 symbols.

The independent link and production build preserved all 1,475 fitted objects, ELF including 20,292 symbols, map, binary and progress CSV. The full Make plan changed only for this owner. All 5,919 linked functions match without drift. The retention audit covers 132 assembly entries. The complete 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
