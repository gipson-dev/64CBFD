# Game triangle plane slopes - 2026-12-28

[solveTrianglePlaneSlopes](../../conker/src/game/generated_13AE20.c#L232) (func_1510E388) emits all 171 words directly, with a 40-byte frame and no relocations. All 45 guard rows were removed.

For packed vertices the solver calculates the first edge before looking up the third vertex. For indirect vertices it indexes a local table of signed halfword pointers directly. Computing the right product first and comparing it to the left product recovers the floating-point register order without changing the denominator. The original six attempts, final failure check and order of output writes remain intact.

## Verification

Run [verify-plane-slopes.py](../../scripts/verify-plane-slopes.py) in WSL after building the US image.

- The raw IDO routine, fitted object, linked slot and reference bytes at ROM offset 0x13B838 agree. The other four functions and their relative bindings are unchanged.
- The guest model checked 5,768 cases including missing, packed and indirect input, degenerate geometry and overlapping outputs. The native 32-bit SDK harness passed 1,444 cases each at -O0, -O2 and -O3 and rejected four deliberate errors. A decoy indirect table checks packed-input precedence.
- The four original call windows covered all 171 solver instructions in 5,760 cases per stream. The full 43-word direction caller passed 12,288 cases per stream, reaching 42 caller words and leaving index 34 unvisited. The four windows cover their call instructions and continuations only. No hardware or gameplay tests ran.
- All 1,475 production objects, the ELF with 20,292 symbols, map, binary and progress CSV remained identical. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. Independent reproduction matched all 67,108,864 bytes of the US ROM with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The ledger falls from 82,624 to 82,579 rows across 963 guarded functions (907 Game, 55 Init, one Debugger). Functions without guards rise to 4,339 of 5,246 Game (82.71%) and 4,956 of 5,919 overall (83.73%).
