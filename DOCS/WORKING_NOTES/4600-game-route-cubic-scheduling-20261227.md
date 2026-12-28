# Game route cubic scheduling

The two [route helpers](../../conker/src/game/generated_76C90.c) now add the fourth control point's contribution last in the cubic and quadratic coefficients. This preserves the grouping of the first three terms. IDO loads and multiplies the control points in an order closer to retail.

| Helper | Prior guards | Remaining | Direct words |
| --- | ---: | ---: | ---: |
| [evaluateRouteCubic](1546-route-cubic-spline-byte-match-20261018.md) (func_150497E0) | 34 | 7 | 42 / 49 |
| [evaluateRouteCubicWithSlope](1547-route-spline-derivative-byte-match-20261018.md) (func_150498A4) | 45 | 24 | 38 / 62 |

All 31 remaining offsets were previously guarded. Eighteen expected compiler words changed. The first routine still swaps f2 and f14 and reverses two commutative operands. The second also schedules the value and slope calculations differently. The guest caller scan found 25 direct calls to the value helper and four to the derivative helper. Both receive a point array, index and float fraction. The derivative helper also receives a slope pointer.

## Verification

Run [verify-route-cubic.py](../../scripts/verify-route-cubic.py) after building. It checks fresh IDO output, the guards, fitted object, ELF and US image. Both existing instruction lineage checks verified the rounded operations and store order. Each raw routine matched retail on 1,024 finite MIPS cases including endpoints, extrapolation and overlapping slope destinations. Native 32-bit GCC with SSE and undefined behavior traps passed those cases at -O0, -O2 and -O3. Raw NaN payloads, exception flags and live gameplay were outside these tests.

All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Make still warns about duplicate recipes. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,894 guard rows remain across 933 Game, 56 Init and one Debugger function.
