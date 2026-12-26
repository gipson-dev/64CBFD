# Debugger register pages directly from C

[Note 4281](4281-debugger-register-pages-20261226.md) left 18 guards on `func_16000590` (`drawFloatingPointRegisters`). All 79 instructions and 14 relocation bindings now match directly with the original 48-byte frame.

The dispatcher passes the saved context in `D_1600389C`. Word 0x4B contains the FPCSR. The 16-register pages start at words 0x4C and 0x6C. Each low word is at index +1 in a big-endian two-word slot. Computing the displayed index from the page base and counter, incrementing the slot before the row, and testing the signed counter against 16 recover the retail SLTI and branch-delay schedule. The separate display number and byte cursor are gone.

## Verification

Run `python3 -B scripts/verify-debugger-register-pages.py`. The check requires zero guards, compares raw IDO bytes and bindings with the object, binds the raw code and verifies the linked Debugger section against the ROM. The dispatcher exercised both pages with all 64 FPCSR masks using modeled drawing calls. The 128 native cases passed at each of -O0, -O2 and -O3. Reading the high word failed at every optimization level. No live crash screen was tested.

All 22 adjacent compact functions retained their bytes and relative relocations. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match with no drift. The inventory retained 132 assembly slots. Independent US ROM verification matched 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The 1,233 guarded functions use 92,286 rows across 1,171 Game, 59 Init and three Debugger routines. The remaining Debugger functions are `func_16000F8C`, `func_16001044` and `func_16000B14`. Another 1,152 private mask and zero-test variants for the float display did not improve the five existing differences.
