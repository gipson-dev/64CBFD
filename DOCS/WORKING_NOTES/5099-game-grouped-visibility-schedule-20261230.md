# Game grouped visibility scheduling

[updateGroupedVisibility](../../conker/src/game/generated_13D350.c#L874)
(`func_15112A80`) projects active records and submits an entire group
in order when any member passes its visibility tests. The high nibble
of the group leader gives the number of additional records.

Accumulating the last index in two steps and using index-first pointer
addition restores the retail operand order. A folded jump after the
opaque alpha store lets IDO emit the duplicated mask load and its
crossing branch displacements. The raw routine emits 448 words with a
240-byte frame and 35 relocations. No insertions remain.

Two guards swap the independent camera offset load and base address
high half at 0x4C and 0x50. The other two move the view exclusion mask
store and reload from sp+0x5C to sp+0x60 at 0xE0 and 0xE8. The padder
rejected four individually corrupted inputs. All 33 neighboring routines
retained their raw code and bindings.

Run `python3 -B -m unittest tools.tests.test_game_grouped_visibility`
with Unicorn available. The [test](../../tools/tests/test_game_grouped_visibility.py)
independently predicts the linked stream from those four changes.
Both streams passed 952 cases covering every active position in groups
of 1 through 16 and seven distances. The guest stack is prefilled so
the test can check skipped members that inherit a prior scratch word.

A private native harness tested groups with initialized distances,
including groups with only one visible member. It passed 8,832 cases
per profile at -O0, -O2 and -O3 and rejected four mutations. Native
testing excludes uninitialized scratch reads and does not establish
portable behavior for those reads.

The private and production links reproduced the baseline ELF. All
1,475 production object hashes, the map, binary and progress CSV
remained unchanged. All 5,919 linked functions match with zero drift.
The 67,108,864-byte US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
