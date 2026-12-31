# Joint triangle transfer scheduling - 2026-12-31

[transferJointTrianglePoint](../../conker/src/game/generated_58F80.c#L1739)
is the native alias for func_1502F490. The actor attachment phase passes
the referenced actor, three coordinate pointers and a joint index.
The routine maps a point between two poses using the joint triangle.
The XZ weights retain their independent bounds and the original vertical
displacement is preserved.

An IDO-only label marks the start of each range scan. The final coordinate
loop reuses i instead of j. These changes leave the floating-point
expressions intact and increase direct output from 229 to 260 of 302 words.
The 312-byte frame and nine relocation sites remain. The 42 remaining guards
include the joint-index register, vertex-base load order and edge pointers.

## Verification

- The [attachment verifier](../../scripts/verify-actor-attachment-positions.py)
  checks the raw hash, all guard words and bindings, the linked transform
  and its caller. All 37 other primary functions and the paired function
  func_1502EEF4 stayed fixed. Both raw and fitted transforms passed seven
  link placements. Corrupting either the expected word or the relocation
  at offset 0x74 failed as expected.
- The [Note 3341](3341-game-joint-triangle-transfer-guarded-match-20261219.md)
  harness compared 2,048 guest cases with the retail matrix helper.
  There were 430 early returns, 824 unchanged results after six calls and
  794 changed results. Native -O0, -O2 and -O3 replayed all 2,048 fixtures
  with a translation helper. All four -O2 mutations were detected.
- Separate interpreter checks covered 1,719 cases with retail, previous
  raw and new raw code, including high joint indices, overlapping ranges,
  output aliases and final rounding. Hardware and gameplay were not tested.
- Production preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked functions match with zero drift.
  The ledger has 66,609 modifying rows and 2,704 checks. The complete
  67,108,864-byte US ROM matched SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
