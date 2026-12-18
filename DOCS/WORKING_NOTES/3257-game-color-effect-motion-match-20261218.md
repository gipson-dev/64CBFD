# 3257 - Color effect motion

Recovered `func_150CD17C` in `generated_FA360.c`. The constructor `func_150CCEB0` selects `D_80089CB8[19]` and `D_80089D60[30]`. Both contain the same callback. The two indirect calls in `func_1513CFE4` are at 0x1513D058 and 0x1513D090. The callback returns one.

The 64-byte motion block at offset 0x110 supplies the direction, vertical acceleration, damping and spin. The callback integrates position and applies horizontal damping once per elapsed frame. Only positive vertical velocity receives that damping. After clamping the vertical component to its minimum, the falling path calls `sinf` and `func_151436B4`, then wraps the phase in either direction. Rotation advances on both paths.

## Verification

- IDO emitted all 264 words directly from C in a 64-byte frame with 12 relocations and no word guards. The constructor retained its compiled bytes after field renaming. All four neighboring routines stayed fixed. Five pairs of links agreed.
- Both callback pointers, the dispatcher and both helper bodies match retail. Across 128 modeled cases all 264 instructions executed. The falling path ran 55 times. The harness compared the helper arguments and modeled their results. The 32-bit native harness passed at -O0, -O2 and -O3 and caught six mutations.
- Mirror and production Make used the existing D_800A0760 read-only data binding. Both matched the independently predicted image across 1,455 objects. All 5,947 other slots and 189,088 protected bytes stayed fixed. Four symbol entries changed order. Production ELF SHA-256 is `5e8f841ceac990b1d6609179c2ae17acf93a4dc49eb744ea3f8ac38df36bbaf8`.
- The sibling recompilation configuration already lists this routine. The PC port was unchanged. No gameplay or hardware tests were performed.

The recount gives 5,221 / 5,527 overall (94.46%) and 4,548 / 4,854 Game (93.70%). Another 30 matches reach 5,251.
