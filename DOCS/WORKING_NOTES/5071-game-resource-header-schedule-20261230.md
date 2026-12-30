# Game resource header schedule

[scanResourceHeaderExtents](../../conker/src/game_305D0.c#L163) (func_15003570) now matches 48 of 62 words directly. IDO folds the jump after DMA. Writing the alignment skip first in the pointer sum places the header in v0 and matches the four byte loads. The other 14 guard offsets were already guarded before this change.

The loop still reads the compressed length after DMA and publishes the low halfword of the big-endian header. Both tables have 7,762 entries. The PC port uses separate recompiled code.

## Verification

- Run `python3 -B scripts/verify-resource-header-scan.py` under WSL after the US build. The [live verifier](../../scripts/verify-resource-header-scan.py) compiles the actual owner, checks each guard and binding, compares the linked slot with retail, and uses the existing guest oracle at production addresses.
- Retail, raw and fitted streams each passed four complete scans including live length changes and buffer aliases into both tables. The null allocator case stops at the first DMA call. The two startup cases cover the five-word window at 0x150078A8 with the next helper modeled.
- Native SDK32 tests at -O0, -O2 and -O3 each passed two full scans and rejected nine mutations. The private harness adjusted its pointer-expression mutation to the new operand order. The historical multi-layout test uses an absent frozen build directory and was not rerun.
- All eight neighboring functions, the assembled object and the private ELF matched the baseline. Production retained all 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions matched without drift. The 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
