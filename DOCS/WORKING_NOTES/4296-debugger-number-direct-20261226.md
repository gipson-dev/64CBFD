# Debugger number renderer directly from C

`func_16001044` (`drawDebuggerNumber`) now emits all 155 instructions and 19 relocation bindings with the original 184-byte frame. Removed 119 word guards. The register pages, stack display and exception summary pass a screen position, format and 32-bit value.

Hexadecimal starts seven columns to the right and draws eight digits backwards. It ignores the glyph return value. Decimal follows the returned cursor and scans a local copy of the ten powers of ten from largest to smallest. Unsigned subtraction preserves the MIPS wrap on INT_MIN, which displays as `-(`. Float mode promotes the input before reusing its stack slot for the formatted text. Signed zeros go to the formatter. Subnormals, infinities and NaNs share the NaN label.

## Verification

Run `python3 -B scripts/verify-debugger-number.py`. It compares fresh IDO output to the fitted object, resolves the relocations and checks the linked Debugger section against retail. All 1,069 guest cases and the same vectors at SDK32 -O0, -O2 and -O3 passed. The tests cover clipping, unsupported formats, integer boundaries and both signs of all exponent classes. Halving the hexadecimal stride failed at all three optimization levels. Drawing and formatting are modeled at the call boundary. No live crash screen was tested.

All 22 neighboring compact functions retained their bytes and relative relocations. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match with no drift. The inventory retained 132 assembly slots. Independent US ROM verification matched 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

There are 92,167 guard rows across 1,232 functions. Game has 1,171 guarded functions and Init has 59. Debugger has two remaining, `func_16000F8C` with five guards and `func_16000B14` with 201.
