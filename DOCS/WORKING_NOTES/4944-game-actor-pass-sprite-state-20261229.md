# Game actor pass sprite state

[renderActorDisplayListPass](../../conker/src/game/generated_58F80.c#L58) scans 25 actors and passes the returned command pointer from each renderer to the next. The signed byte local spriteState holds the constant two. The actor state remains unsigned in the record. The dispatch still reads it again after the filter callback, which can change it.

Words 47 and 88 now match directly. The nine guards left from [Note 1005](1005-game-actor-display-list-scan-match-and-live-callback-state-20261005.md) exchange the registers holding one and seven and preserve the corresponding comparisons. The 72-byte frame and all 20 relocation sites match.

## Verification

Run `python3 -B scripts/verify-actor-display-scan.py` against a US build. This uses the historical behavioral fixtures with the live function and record layout. It compares the isolated compile to the bound Make object, verifies the remaining guard cycle and compares the linked caller and renderer slots to retail. The historical placeholder assertions no longer apply. The three direct calls remain at ROM offsets 0x46C48, 0x46D58 and 0x47260.

Each of the retail, compiler and guarded bodies passed 4,868 guest cases. The native 32-bit O2 harness passed 194,123 cases including all state bytes and callback mutations. Callbacks were modeled. The isolated SDK32 compile exports renderActorDisplayListPass. Strict native compilation of the whole file still reports unrelated unused locals, an unused label and an undeclared func_150A9984. No hardware or gameplay run was performed.

Both IDO profiles preserved the other 37 functions and their bindings. The independent and production ELFs, 1,475 object hashes, map, binary and progress CSV stayed identical. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. All 5,919 converted functions remain exact. The project has 75,690 guard rows including 72,839 modifications and 2,851 checks.
