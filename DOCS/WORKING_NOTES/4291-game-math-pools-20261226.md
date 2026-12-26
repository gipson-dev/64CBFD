# Game math literal pools

Four leaf functions now emit all 105 instructions directly from IDO. The separate translation units give each literal a zero addend. The existing object padding tools bind each reference to the original retail address.

| Function | Name | Words | Literal | Removed guards |
| --- | --- | ---: | --- | ---: |
| `func_15144B68` | `wrapRadiansInclusive` | 24 | `D_800A56A4` | 2 |
| `func_1514672C` | `isPointWithinWorldBounds` | 30 | `D_800A56C4` | 3 |
| `func_1515F040` | `storeClampedMatrixFixedPoint` | 27 | `D_800A6520` | 3 |
| `func_1515F0AC` | `storeClampedMatrixInteger` | 24 | `D_800A6524` | 3 |

The angle difference calculation wraps both inputs and retains an exact positive turn. Position checks read X, Y and Z from the caller's point. The horizontal and upper limit is 19500, while the lower Y limit retains its separate `D_800A56C8` load. The matrix route writes three saturated 16.16 reciprocals and one truncated integer. IDO now schedules the lower clamp load in each comparison gap without dropping either hazard nop by patch.

## Evidence

Make checks the pool contents, addends, extents and bindings. Changing each pool independently to zero was rejected. All four raw payloads and 14 relocations matched the existing slots after literal binding. Both owner objects matched exactly, including neighboring functions.

Run `python3 -B scripts/verify-game-math-pools.py` with Unicorn and the native32 test dependencies. Retail MIPS provided the expected outputs for 517 angle, 343 position, 39 fixed-point and 13 integer inputs. All 912 cases agreed at each of -O0, -O2 and -O3. These tests use retail constants and finite inputs. No live gameplay check was performed.

Focused Make preserved 1,475 object hashes, ELF, map, binary and progress CSV. Existing Make recipe and unrelated pointer warnings remain. The inventory retained 132 assembly slots. All 5,919 linked C functions match with zero drift. The independent US ROM check matched 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The 1,245 guarded functions use 92,412 rows across 1,182 Game, 59 Init and four Debugger routines.
