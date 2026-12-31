# Game matrix to quaternion

[matrixToQuaternion](../../conker/src/game/generated_770F0.c#L25)
(`func_15049CB8`) now emits all 137 words and six relocations directly.
The [previous match](3205-game-matrix-quaternion-match-20261217.md)
needed seven guards. IDO schedules the return-address reload in the
positive trace branch delay slot when the branch ends in a labeled return.
The fallback now scopes the third axis locally and reads the selected
diagonal directly. Strict comparisons preserve axis priority on ties.

## Verification

- The fitted object matched the prior object. The production Make rebuild
  preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
  All 5,919 converted functions still match with zero address drift.
- The 67,108,864-byte US ROM retained SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
- Run `python3 -m unittest tools.tests.test_game_matrix_quaternion`
  from the repository root. Five tests passed, including the caller
  window at 0x150397A8 and the 548-byte ROM slot at 0x77168.
  Each of 139 matrices used a separate output and an output overlapping
  each of the four input rows. All 695 guest cases matched the float32
  reference and covered every instruction. The same cases passed at
  -O0, -O2 and -O3 in native tests. These checks do not establish
  gameplay or hardware floating-point behavior.
- The assembly inventory and Debugger floating-point regressions passed.
