# Game route cubic direct matches

Both [route helpers](../../conker/src/game/generated_76C90.c) now match directly from C. This removes all 31 guards remaining after [Note 4600](4600-game-route-cubic-scheduling-20261227.md).

| Helper | Removed guards | Direct words | Frame |
| --- | ---: | ---: | ---: |
| evaluateRouteCubic (func_150497E0) | 7 | 49 / 49 | 16 bytes |
| evaluateRouteCubicWithSlope (func_150498A4) | 24 | 62 / 62 | 32 bytes |

The two coefficient expressions share the negative half of the first sample. IDO can reuse that product directly. Both helpers save the center sample and compute the polynomial offset separately before adding the center. The derivative helper must read the center before writing the slope because the output can point into the same input window. The signatures and the 25 and four direct call sites respectively are unchanged.

## Verification

[verify-route-cubic.py](../../scripts/verify-route-cubic.py) rejects any guard on either function and compares the fresh IDO code, fitted object and linked ELF with retail. Each helper ran on 1,024 finite MIPS cases including endpoints, extrapolation and overlapping slope destinations. Native 32-bit GCC with SSE and undefined behavior traps reproduced the retail results at -O0, -O2 and -O3. Every profile rejected a mutation that reads the center after the slope write. Live gameplay and native NaN payloads were outside the test.

All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Make still warns about duplicate recipes. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,846 guard rows remain across 930 Game, 56 Init and one Debugger function.
