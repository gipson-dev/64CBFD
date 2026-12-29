# Game activity tile origins

[updateActivityTileOrigins](../../conker/src/game/generated_10CD70.c#L36) (func_150DF920) now emits 129 of 172 words directly. See [Note 2898](2898-game-activity-controlled-tile-origins-guarded-match-20261205.md) for the original recovery.

Reading X before computing the biased Y coordinate restores the floating register assignments at words 28, 30, 33 and 34. Typed Gfx pointer addition restores three command address calculations at words 92, 100 and 119. Assigning the inactive tile coordinates in reverse order recovers word 150. Guards at 125 and 149 check the new compiler input with unchanged retail replacements. The remaining 43 guards include the 72-byte compiler frame versus 112 bytes in retail.

## Verification

The [live regression](../../scripts/verify-activity-tile-origins.py) compares the raw compiler output and the production object with the patch table, then checks the linked slot, caller and dispatch table against retail. The model ran 305 cases across four rounding modes with 170 of 172 words reached. Words 142 and 143 are the unreachable signed division correction. The 192 caller cases exercise all 43 caller words, including slot seven. SDK32 passed 8,192 executions across -O0, -O2, -O3 and LTO and detected seven altered source controls. This covers modeled providers without claiming hardware or visual acceptance.

All 1,475 production object hashes, the isolated and production ELFs, map, binary and progress CSV stayed identical. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The ledger has 75,785 rows comprising 72,934 modifications and 2,851 checks. No assembly decisions or function counts changed.

## Rejected reset trial

Keep the five existing guards in resetParallelContextArrays (func_1508DA1C). Reordering the source assignments reduced the mismatch to words 29 and 30 but changed which array each register addressed. With first count zero and second count one, raw writes began at offsets 0x10F0, 0xFF0, 0xF70. Retail writes 0xF70, 0xFF0, 0x10F0. No reset changes were installed. A future solution must preserve the write order and the dispatcher's v0 behavior described in [Note 4722](4722-game-parallel-array-reset-20261228.md).
