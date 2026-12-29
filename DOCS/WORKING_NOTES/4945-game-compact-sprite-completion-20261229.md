# Game compact sprite completion

[updateCompactSprite](../../conker/src/game_1944C0.c#L487) keeps its completion flag across the update callback. Declaring the packed position before the flag places the byte at sp+0x1B instead of sp+0x1F. IDO now emits the original store and reload at words 40 and 44. The 32-byte frame and all 11 relocation sites are unchanged.

Of the 38 guards in [Note 2640](2640-game-compact-sprite-lifetime-motion-guarded-match-20261122.md), only the 36 motion block differences remain. The symbolic check compares seven stores, the live registers and multiply results, and the branch. Tick reads still follow stores one, three and five. The unguarded load order differs, so identical raw fault timing remains unproven.

## Verification

Run `python3 -B scripts/verify-compact-sprite-update.py` after building US. The check covers the raw IDO digest, flag slot, symbolic motion block, patch table, object bindings, ELF and retail slot. Separate trials rejected 6,240 one-bit changes to the raw code.

The private replay used the live sprite record and body with the original guest reference object. Each of three streams passed 3,477 guest cases and 324 caller cases. Other checks covered 36 rebased runs, 229 fitted versus retail access prefixes and 48 public store boundaries. Native SDK32 O0, O2 and O3 each passed 2,710 cases. All 24 source controls were rejected. The isolated native symbol compiled successfully. Strict native compilation of the entire file still encounters an integer-to-pointer assignment in func_15167A68. No hardware or gameplay run was performed.

The other 41 raw functions and bindings remained unchanged. The isolated and production ELFs, all 1,475 object hashes, map, binary and progress CSV stayed identical. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The project has 75,688 guard rows including 72,837 modifications and 2,851 checks.
