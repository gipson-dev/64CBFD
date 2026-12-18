# 3258 - Pulse effect update

Recovered `func_151C82D0` in `generated_1F4650.c`. The slot at 0x80089D20 supplies the callback for the indirect call at 0x1513D058 in `func_1513CFE4`. It accepts a record pointer and returns one.

The state starts at offset 0x110. When flag 1 is set, the timer wraps at the period and selects the active interval using a strict comparison with the duration. During active intervals the callback advances two angles and recomputes both offsets. It also updates linked bytes and alternates bit 0x20000 across parts 0, 1, 3 and 4. The alternate selector toggles only when elapsed time exceeds one during an active interval. Flag 8 independently controls byte 0x5C and the phase advance.

## Verification

- IDO emitted 233 words directly from C in a 32-byte frame with 18 relocations and no guards. Raw, compact and padded code matched. All 45 adjacent compact functions retained their identities. Five pairs of links agreed.
- The table entry, dispatcher, `func_15144B68` and `func_150AD78C` match retail. The guest harness modeled helper returns and compared 128 cases across retail, compact, padded and linked code. It executed 212 of 233 instructions. Branches skip duplicated loads at word indices 33, 89 and 153. The modeled byte values did not exercise the conversion fallback at indices 196 through 213.
- The 32-bit GCC harness reproduced the calls and outputs at -O0, -O2 and -O3. It rejected six mutations involving the timer, attachment, elapsed time, flags and phase scale.
- Isolated and production Make builds agreed with the independent prediction. The audit covered 1,455 objects, 5,947 unchanged slots and 189,088 protected bytes. Two symbol entries changed order. Production ELF SHA-256 is `378b272ae5b1175c4fa04fbd7fde815662360514da5471e04a3930c9e90ee33f`.
- The sibling recompilation configuration already lists this routine. The PC port stayed unchanged. No gameplay or hardware tests were performed.

The recount gives 5,222 / 5,527 overall (94.48%) and 4,549 / 4,854 Game (93.72%). Another 29 matches reach 5,251.
