# Class 53 owner event dispatch

[dispatchClass53OwnerEvent](../../conker/src/game_18D770.c#L200) (func_151604A0) now matches all 88 words without instruction guards. The retail image contains its callback pointer at 0x230A48. The three arguments are the owner, the event pointer carried as an s32 and the command byte.

Reading the owner identity through a byte pointer at struct225.unk12 restores the two loads in retail order. The compiler puts 12 outer and 35 inner switch destinations in a single pool. Bind the pool to jtbl_800A6A18_game using the existing Makefile rule. IDO supplies the second table offset of 0x30. This removes the other four guards.

[Verification](../../scripts/verify-class53-owner-event.py) checks the raw code, eight relocations, all 47 rebased destinations and the linked retail slot. All 256 commands ran with both identity outcomes and both callback states in MIPS emulation and in 32-bit native tests at -O0, -O2 and -O3. Reversing the identity check, changing state 11 and suppressing callback dispatch each failed as expected. External calls were stubbed. Gameplay and hardware were not tested.

The private and production links preserved the ELF. The 1,475-object audit found no unexpected changes. Existing Make recipe and IDO pointer warnings remain. All 5,919 linked C functions match without drift. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 88,838 guard rows cover 1,050 Game, 57 Init and one Debugger function. Assembly remains at 84 Game, 47 Init and one Debugger slot.
