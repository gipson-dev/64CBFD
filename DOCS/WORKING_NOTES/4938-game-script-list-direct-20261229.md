# Game script list direct

[insertOrderedScriptNode](../../conker/src/game_C8950.c#L137) (func_1509B810) matches all 59 words and both D_800D2F48 relocations directly from C. This removes the final two guards from [Note 4697](4697-game-script-list-insertion-scheduling-20261228.md).

## Register lifetimes

The backward scan compares the cursor with the list tail before any link is changed. IDO keeps the original tail in v1 and copies it to the walking cursor in v0. Only the prepend path needs the old head. Keeping that pointer separate recovers words 5 and 7 while preserving the predecessor read on the last iteration, ordering of equal keys and the zero-byte frame.

## Verification

The [regression](../../scripts/verify-script-list-insertion.py) rejects any guard for this function. It requires exact raw bytes and both relocations, then compares the independently rebased original with the compiler object and the production object using both GNU linking and direct binding.

The suite passed 2,433 guest cases including 324 alias cases, 73 access cuts and 160 caller cases. Native -O0, -O2 and -O3 each passed 589,825 cases including every unsigned 16-bit kind. Eight negative controls failed as expected. The guest suite reaches 57 words. The remaining two are covered by static byte comparison.

All 16 neighboring functions and all 1,475 production object hashes stayed identical. Independent and production links reproduced the baseline ELF, map, binary and progress CSV. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

There are 75,762 guard rows, comprising 72,911 modifications and 2,851 checks. Game has 68,717 rows. Init remains at 50 guarded functions and Debugger at zero. Assembly retention is unchanged.
