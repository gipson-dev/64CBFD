# Surface quad builder candidate - 2026-12-23

Superseded by [Note 3953](3953-game-surface-quad-builder-20261223.md). The verifier now compiles production C.

The [C candidate](https://github.com/gipson-dev/64CBFD/blob/a55e58b4/scripts/fixtures/surface_quad_1513e2ac.c) for func_1513E2AC is a test fixture. The assembly provider in game_169510.c stays active. No conversion or guard credit is claimed.

## Caller contract

The US image has no literal pointer to the builder and three direct Game calls. The wrappers pass the allocated record, zero for indirect vertices, a packed triangle, position, half extents and angle. A failed allocation skips the builder. Builder failure releases the record through func_1516972C and returns null.

| Wrapper | Call site | Packed input |
| --- | --- | --- |
| func_1513C650 | 1513C708 | fourth argument |
| func_1513C73C | 1513C7D0 | fourth argument |
| func_1513C804 | 1513C8A0 | fifth argument |

The packed path uses func_15144E80 and normalizes both axes in place through func_15145128. The alternate path asks func_1510E388 for two slopes. With both pointers null it fails. Synthetic indirect input exercises the otherwise unobserved slope success path, including the half-unit Y bias. Only the first three halfwords of each 16-byte vertex at record + 0x40 may change.

## Reproduce

From the repository root in the configured Linux environment with the tools submodule, IDO 5.3, MIPS binutils, Unicorn 2 and both US binaries available, run:

    python3 -B scripts/verify-1513e2ac-quad.py

The [verifier](../../scripts/verify-1513e2ac-quad.py) substitutes the fixture in a temporary owner copy and binds its six calls directly. An optional compact object path skips compilation. It traps fall-through into the unused retail tail. The full owner emits existing pointer conversion warnings outside the fixture.

- 1,536 direct cases cover six input paths at every byte angle. Retail and raw IDO use the real MIPS math and geometry routines. Compare return, stack restoration and all 160 record bytes.
- 72 additional cases run the three retail wrappers with allocation and release stubbed. Check forwarded arguments, cleanup, return and record bytes.
- A separate local 32-bit GCC replay at -O0 and -O2 with UBSan used recorded normalized axes and slopes. The same 1,536 record outputs matched. Angle, basis-sign and slope-bias mutations each failed at both settings. This replay is separate from the checked-in guest verifier.
- The independent production US ROM check passed at 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Gameplay remains untested.

## Matching handoff

The 0x110 frame, basis buffers at SP+0xE0 and SP+0xD4, slope outputs at SP+0xC0 and SP+0xBC, and corner buffer at SP+0x98 agree. The candidate emits 269 of the required 271 words by length. Only 100 words agree at identical offsets after binding. A same-length variant scored 56. Keep the existing s32 angle ABI during further experiments. Investigate the basis pointer spill at SP+0x74 versus retail SP+0x70, the delayed reload after the second normalization and the slope loop's early absolute-value and square computations before considering guards.
