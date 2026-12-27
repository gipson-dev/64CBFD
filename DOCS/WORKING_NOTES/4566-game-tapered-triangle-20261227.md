# Game tapered triangle renderer

[drawTaperedTriangle](../../conker/src/game/generated_183640.c#L246) (func_151564F8) draws a camera-facing triangle. It places the tip at the end point and offsets two vertices around the start point using the scaled cross product. A zero cross product gives zero width.

Separating the fixed render flags 1 and 4 restored 71 of the 108 guarded words. The remaining 37 locations cover scratch registers, floating-point scheduling and private stack slots. Thirteen expected words changed at existing locations. No new locations were added. The 256-word body retains its 152-byte frame and all 12 relocation sites. A ray component reorder left 33 differences but introduced three new locations, so the original access order stays intact.

## Verification

- The [regression](../../scripts/verify-tapered-triangle.py) checks the raw and fitted words, relocations and retail bytes. The raw build passed 1,568 guest cases, 40 connected cases, four alias cases and 16 dispatcher cases. The checks compare public memory, calls, return values and guest memory access order.
- The SDK32 replay used the current source with 1,568 cases at each of -O0, -O2 and -O3. All ten negative controls were detected. The numeric tests cover finite inputs with round-to-nearest and defined coordinate conversions.
- All 1,475 production object hashes, the ELF, map, binary and progress CSV stayed identical. All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The build still reports duplicate Make recipes and six unrelated pointer warnings. No gameplay or hardware testing was performed.

85,115 guard rows remain across 952 Game, 56 Init and one Debugger function. Compiler-only matches now total 4,294 Game, 436 Init and 180 Debugger.
