# Game aim camera schedule

The native name for `func_15126378` is `updateAimCamera`. In
`conker/src/game_14FF90.c`, IDO folds a jump to the immediately following
button test after the zoom clamp. This changes scheduling without adding
a runtime branch. Keep the label when refactoring the input checks.

The compiler now matches 868 of 1,130 words after binding relocations,
up from 851. Guard rows fell from 294 to 277. Both this routine and
`applyActorGroupChannels` still need guards, so the guard-free function
count stays at 5,087. Together the two changes remove 42 modifying rows.

## Verification

- Compared all 43 neighboring functions and the padded owner with the baseline.
- Updated `tools/tests/test_game_aim_camera_15126378.py` to use the current
  direct IDO recipe. The test checks the caller bytes, constant pool, guard
  ledger, padded object and retail slot. It replays 16,384 cases on retail and
  compiler code and compares 1,024 native vectors at -O0, -O2 and -O3.
- The focused Make rebuild keeps the other owners fixed. All 1,475 object
  hashes and the linked ELF, binary, map and progress CSV agree with the
  baseline. The US ROM verifier independently checks the complete image.
- The sibling port uses separate generated code. No port or Release changes.
