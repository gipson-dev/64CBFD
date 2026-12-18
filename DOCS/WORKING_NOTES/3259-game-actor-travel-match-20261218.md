# 3259 - Actor travel

Recovered `func_151179BC` in `generated_142560.c`. The primary pointer at 0x80088FD8 belongs to entry 70 of the 12-byte `D_80088C90` table. The script handler `func_1509E900` installs it at record offset 0x38. Both calls in `func_15113E54` pass that record in a0 at 0x15113EE8 and 0x15113FC0.

The callback packs the starting coordinates into two words and marks Z as initialized with bit 31. The high half of the parameter supplies the signed travel limit and the low half supplies the hold duration. Mode 2 increases the distance by six up to the limit. Mode 3 holds there and reloads the timer when either inhibit bit is set or the duration is zero. Mode 1 reduces the distance by three and switches to idle when the distance is below three. Idle restores the saved origin. A negative limit reverses the displacement along the rotated axis.

## Verification

- IDO emitted 224 words from C in an 88-byte frame with 21 relocations and no guards. Raw, compact and padded code matched. All 83 other compact functions retained their identities. Five pairs of links agreed.
- The preset, installer, dispatcher and three helpers match retail. Across 128 guest cases both call sites ran and all 224 instructions executed. The harness ran the original `func_150AD9A0` distance code and modeled `cosf` and `sinf`. It compared calls and writes across retail, compact, padded and linked code.
- The 32-bit GCC harness reproduced the calls and outputs at -O0, -O2 and -O3. It rejected six mutations covering extension, retraction, timer expiry, direction, origin validity and rotation.
- Isolated and production Make builds matched the independent image prediction. The audit covered 1,455 objects, 5,947 unchanged slots and 189,088 protected bytes. Six symbol entries changed order. Production ELF SHA-256 is `58847061ee491f58b1f5ece05a485931b6abb1ed897f75a623e27b9dfcedf4ce`.
- The sibling recompilation configuration already lists the function. No PC port changes, gameplay checks or hardware tests were made.

The recount gives 5,223 / 5,527 overall (94.50%) and 4,550 / 4,854 Game (93.74%). Another 28 matches reach 5,251.
