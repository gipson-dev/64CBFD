# Per-view billboard callback

The second entry in the draw callback table points to `Vtx *func_151408A4(u8 *actor, s16 view)`. It returns the first vertex of a camera-facing quad or NULL. [Note 3572](3572-game-billboard-replay-20261220.md) describes the caller and earlier drafts. The private build instructions there are historical.

## Matching evidence

The complete IDO function occupies 576 words in a 280-byte frame. Before adjustment 157 words agree in place. The other 419 words have expected-value guards. The compact object supplies the instructions and relocation bindings to `tools/experiments/game_billboard_schedule.py`. It derives the ledger fields without reading the ROM.

The schedule moves the two independent zero loads around the dot product, uses the branch-likely delay slot to reload the weight on the unclamped path and moves the high half of the threshold address to the join. The depth sample uses the same upper three bits and eleven-bit mantissa. Projection failure already returned before the later visibility check, so its redundant depth initialization is unreachable. The adjusted code uses that space for the second load of the constant at the visibility join.

The geometry schedule keeps the X and Z centers in f16 and f18, moves the squared distances to sp+80 and sp+76 and reuses these slots after the horizontal length calculation. It changes the allocation of axis spills and the order of independent operations. The four corners retain their original winding and use two shared vertical coordinates. The last stores apply the visibility ramp and optional attachment opacity.

## Verification

Run `python3 -B -m unittest tools.tests.test_game_billboard_151408a4` with the US files, production ELF, IDO, Unicorn and 32-bit GCC. Tools commit `939b132a` checks the raw code hash, all guard fields, the padded slot and 15 neighboring payloads and relocations. Both guest builds agreed with the reference across 768 inputs including 512 quads. Native GCC at -O0 and -O2 agreed across 146,116 trace bytes. These fixtures control helper responses. Live rendering remains untested.

The 2,304-byte slot at ROM 0x16DD54 has SHA-256 `b5948f77aa6832d77c9b8c45c03d66dd698d8b7e7a7f51e67aaf2ee72684ae95`. The independent prediction, isolated Make and production ELF agree at `d56b0b9d0ac784b770a03e56ec79072409f0206f6eb04a2b2a74943fc0d1236b`. All 5,922 other linked bodies, 1,454 other objects and 189,088 protected bytes were preserved. The production recount reports 5,462 / 5,511 with zero address drift.
