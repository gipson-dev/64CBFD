# 3250 - Burst and trace

Recovered `func_150FF840` in `generated_12C1E0.c`. The calls at 0x15071458, 0x15071494 and 0x150714D0 select three samples, neither option or a trace. The actor's matrix pointer and low nibble at 0x74 gate the burst independently. Integer draws for variant and intensity precede the speed draw. The trace uses actor state plus 0xB0 when available and falls back to a 100-byte stack buffer.

## Verification

- IDO emitted the 296-byte frame and all 203 words directly after symbol resolution. Fourteen relocation entries bind seven float constants from ROM 0x246C30. No scheduling or register edits were required.
- The new constants precede the four constants for `func_150FFD84` in the compact object. Four existing low-half input checks moved by 28 bytes. The padded object preserved all 15 neighbors, including that burst and the point helper whose second parameter is now a vertex pointer. All 36 relocations agreed across five pairs of links.
- Retail, raw, compact, padded and linked instructions agreed for 128 cases covering all 203 words with modeled helpers. The 32-bit native harness passed at -O0, -O2 and -O3 and rejected six mutations. The harness varies flags at the three call sites to exercise additional combinations.
- Private and production Make matched the independent image prediction across 1,455 objects. 27 symbol entries changed order. All 5,947 other function slots and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `9efb73eab230adc32f51be0bd2fdf4c0fd7601cb4c4c3e69265791957d9559e1`.
- The sibling recompilation configuration already lists this function. No port changes, gameplay or hardware tests were made.
- The matrix and trail candidates `func_15189118` and `func_151C6A28` remain private with no matching credit.

The recount gives 5,214 / 5,527 overall (94.34%) and 4,541 / 4,854 Game (93.55%). Another 37 matches reach 5,251.
