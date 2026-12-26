# Reflected overlay texture coordinates

[Note 3582](3582-game-reflected-overlay-candidate-20261220.md) identified four calls from func_15180580 to func_1517FB9C. The native alias is emitReflectedTextureRectangles. Two meaningful locals replace the unused two-word pad. The floating-point ratio sets the derivative. The texture span converts texels to units of 1/32 texel for reflected origins.

IDO now places the two alternate stores and reload at sp+0x48 directly. The remaining 13 instructions remap six private stack slots. In hexadecimal the raw to retail offsets are 00 to 04, 04 to 08, 08 to 40, 40 to 44, 44 to 4C and 4C to 50. The frame remains 216 bytes. The raw object matches 620 of 633 words with all four relocations preserved. This is still guarded C.

## Verification

Run `python3 -B -m unittest -v tools.tests.test_game_overlay_1517fb9c` from the configured Linux checkout. The test derives all 13 rows from the stack accesses and checks the ledger, fitted object, linked ELF and retail bytes. It also compares 1,024 cases across retail and raw IDO MIPS, an independent model and native 32-bit C at -O0 and -O2. Changing the sign of a texture step breaks packet equality as expected. This verifies emitted packets, cursor and canaries. No rendered frame or hardware test.

All 27 neighboring functions retained their bytes and relative relocations. Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,156 guard rows remain across 1,188 functions, including 1,129 Game, 58 Init and one Debugger function.
