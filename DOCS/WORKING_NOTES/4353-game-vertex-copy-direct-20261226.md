# Vertex texture coordinate copy directly from C

[Note 4324](4324-game-vertex-copy-spill-20261226.md) left two frame adjustments in func_1503D804 (copyVertexTextureCoordinates). Direct table access removes the local slot pointer. After publishing the buffer the routine reuses the resource ID as the loop index. The caller func_1503CF20 and signed argument and result remain unchanged.

The selected unrolled IDO profile now emits the retail 56-byte frame and all 96 instructions with seven relocations. Both owner profiles preserved the instructions and relative relocations of the other 14 functions.

## Verification

Run `python3 -B scripts/verify-game-vertex-copy.py` in the configured Linux environment.

- The bound routine and linked ELF match all 384 retail bytes.
- The guest tests passed 434 cases covering the identity gate, allocation failure, mutations during allocation and overlapping buffers.
- Native 32-bit tests passed 66,896 cases each at -O0 and -O2, including every halfword value. A deliberate substitution of a position component for a texture coordinate failed as expected. Callbacks are modeled. No hardware or live gameplay test.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,159 guard rows remain across 1,188 functions, including 1,129 Game, 58 Init and one Debugger function.
