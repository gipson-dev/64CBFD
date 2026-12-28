# Game menu interpolation direct match - 2026-12-28

[interpolateMenuPosition](../../conker/src/game/generated_E4070.c#L376) (func_150B73F0) emits all 37 words directly from the existing IDO profile. The leaf has no frame or relocations. All 24 register guards from [Note 574](574-game-fixed-point-coordinate-interpolator-match-20260930.md) are gone.

The menu callback table D_8008CA20 at 0x8008CA20 uses slot 7 for this void(void *) callback. The record now names the signed endpoints, elapsed time, duration and output coordinates. Loading six inputs into locals recovers the retail register allocation. Multiplying elapsed time by 65536 avoids left-shifting negative signed values. Unsigned products retain the low 32 bits before signed arithmetic shifts. The caller must avoid zero divisors and INT_MIN divided by -1 in native C.

## Verification

- [The regression](../../scripts/verify-menu-interpolation.py) compares raw and fitted instructions and the linked US slot. It also checks the callback registry and the full dispatcher at 0x15168BAC against the ROM.
- Unicorn ran 450 cases directly, 450 through slot 7 and 450 through the slot-zero skip. All 37 words were visited. The model stops at break 7 or break 6 for invalid divisions and checks that memory remains unchanged. It does not simulate exception handling.
- The SDK32 callback passed 400 defined cases each at -O0, -O2 and -O3 under UBSan. A deliberately halved scale failed at all three levels. No hardware or visual acceptance was tested.
- All 21 fitted functions, 1,475 production object hashes, both independently predicted and actual ELF bytes including 20,292 symbols, map, binary and progress CSV stayed identical. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift. The assembly audit retained 132 entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

4,970 of 5,919 functions (83.97%) are guard-free. The remaining 82,149 rows cover 949 functions (893 Game, 55 Init and one Debugger).

## Next investigations

For Init func_100114D0, -Wo,-no_const_in_reg plus moving the result declaration before nearest and initializing nearest before entry left four register fields at words 9, 10, 13 and 15. Verify the caller, squared distance wrap and result pointer before installation. Game func_15034728 and func_151918BC improved privately with -Wo,-nordstore. No credit for those trials.
