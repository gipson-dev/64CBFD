# 3255 - Actor image renderer

Recovered `func_15184FA4` in `generated_1B1600.c`. The renderer selects a projection matrix for the camera and current buffer, submits the actor with three cleared parameters, and uses the image at `D_800DF088` as an intensity texture. Actor byte 0x1C8 plus the test for 0xFF at 0x127 selects two passes at level zero, one at level one and none above that. The function restores the view, sets actor byte 0x123 and returns the next display-list pointer.

## Verification

- IDO emitted 300 words with a 216-byte frame and 27 relocations. After binding, 297 words matched directly. Three expected-word guards at offsets 0x434 through 0x43C move the cursor advance past the two final pipe sync stores. The stores use the old pointer in v0 and the advance updates s0. No words were added or removed.
- Five pairs of links agreed. All five helper bodies match retail. The caller `func_15186794` is still a stub. The ROM call at 0x15186C88 clears s1 in the delay slot. At 0x15186CA4 the caller adds eight to the returned pointer. The graph records a retail-only call.
- Modeled guest execution covered all 300 words across 128 cases. Retail, raw C, padded and linked code agreed on the command writes and helper arguments. Native 32-bit C passed at -O0, -O2 and -O3 with symbol addresses normalized and caught six mutations.
- Mirror and production builds agreed with the independent image prediction across 1,455 objects. All 31 neighbors, 5,947 other slots overall and 189,088 protected bytes stayed fixed. Seven symbol entries changed order. Production ELF SHA-256 is `b18969eef6a3d9279c455e04b3c0ed8e30fdbe2322f155ec467c4626a642f8a0`.
- The sibling recompilation configuration already lists this routine. The PC port was unchanged. No visual or hardware tests were performed.

The recount gives 5,219 / 5,527 overall (94.43%) and 4,546 / 4,854 Game (93.65%). Another 32 matches reach 5,251.
