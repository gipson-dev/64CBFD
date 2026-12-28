# Game parallel array reset - 2026-12-28

[resetParallelContextArrays](../../conker/src/game/generated_B3020.c#L3622) (func_1508DA1C) now emits 47 of 52 words directly. This retires 14 of the 19 guards in [Note 1588](1588-parallel-array-reset-complete-match-20261019.md).

Capture the first output base before deriving the other five arrays, then initialize the counter. Both loops read their bounds through D_800D23B0 while keeping their destinations in the original context. IDO retains the eight-byte frame and both relocations. The remaining five instructions at +0x74 through +0x84 initialize the second loop cursors and enabled flag in a different order.

When the second count is nonpositive, the raw branch delay slot sets v0 to the first context plus 0xF70. Retail leaves v0 at that context plus 0xEB0. The C interface is void, but script dispatch case 10 propagates the register through its epilogue. Preserve the guards until that ordering matches.

[Regression](../../scripts/verify-parallel-array-reset.py) compares fresh IDO output with the fitted object and linked Game section. All 52 words were visited in 1,728 paired guest cases with two stack phases and four context redirection modes. Ordered accesses and final memory agreed. The linked call at 0x1509E0F8 through the dispatcher epilogue passed 384 cases including the v0 check. SDK32 compared 1,280 words per buffer for 384 cases at each of -O0, -O2 and -O3 and detected five controls per profile. Redirection cases are guest-only. The alias inventory passed at 799 names.

Against 0ad909c24 the independent link and production build preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary, progress CSV and Make plan. All 5,919 linked functions match without drift. The inventory retained 132 assembly entries and the 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
