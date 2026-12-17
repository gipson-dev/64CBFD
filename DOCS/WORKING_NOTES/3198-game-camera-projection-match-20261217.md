# 3198. Camera pivot projection, 2026-12-17

`func_1512AD54` in `conker/src/game/generated_157840.c` matches all 235 retail words at ROM 0x158204. Thirteen of this file's 15 functions now match. All 14 neighbors kept their compiled bytes.

## Camera behavior

The routine tests whether the camera can update, adjusts the pivot height, and projects the pivot into the player's viewport. It clamps the projected column and row to integer limits, then compares them with the original floating-point bounds. An out-of-bounds sample clears the valid flag and returns before the depth scan.

A valid sample runs the bidirectional depth scan and horizontal edge response. When the absolute offset exceeds three degrees, the routine rotates a copy of the camera position around the pivot and smooths each axis separately. It then applies the vertical correction and clears the pending state.

The exact caller `func_1512B100` passes the actor at 0x1512B184. The explicit pointer cast preserves its original machine code. All eight outgoing calls reach verified functions, including three calls to `func_150495B0`.

## Verification

- IDO emitted 234 words and the retail 112-byte frame. The ledger leaves 191 words unchanged and adjusts 43 for scheduling, register and stack allocation, branch distances and the operand order of a floating-point equality comparison. Five entries check relocations. Moving the flag clear before the branch leaves a single delay-slot nop. All 28 relocations matched in ten links at five placements.
- Retail, raw and padded guest execution agreed on 1,344 cases. With modeled callees, 71 returned immediately, 759 failed the bounds check, 255 skipped rotation and 259 reached all eight calls. Four duplicate instructions after unconditional branches and their delay slots were unreachable. The other 231 instructions ran.
- Native C passed the same cases at GCC -O0, -O2 and -O3. The harness detected all seven deliberately changed implementations. These checks cover the caller with controlled helper results. Gameplay remains untested.
- Isolated and production Make produced the predicted ELF. The 836 changed bytes comprise 708 function bytes, 52 symbol-table bytes and 76 string-table bytes. Five pairs of symbols changed order. The target size grew from 12 to 940 bytes. All 1,454 other objects and 189,088 protected data bytes remained identical.
- Both suites passed 471 tests. The shared audit checked 11,479 prior tools and fixtures. The sampled PC-port source still has a stub. Its active build provenance remains unverified. Release and saves were untouched.

The recount reached 5,162 / 5,527 (93.40%) overall and 4,489 / 4,854 (92.48%) for Game. Address drift stayed at zero. Another 89 matches reach 95%.

ELF SHA-256 `c2b03ee5b6311d93f012c65b7817daf0d8bd9f61e3212a55138ec97eef360830`

Private evidence SHA-256 `b0c9ec91ec70e29b30191183f2932e412c68143b9d526dd33a3b52cd9788495d`
