# Game attachment points scheduling

[updateAttachmentPoints](../../conker/src/game/generated_1B74A0.c#L34)
(`func_1518A094`) handles selector 2 in the record dispatcher. The subtype
callback writes a single byte and can replace the resource. Reload the
resource after the callback, then keep the matrix table pointer separate
from the selected matrix used for both point transforms.

The raw IDO object matches 77 of 96 words and retains the original 80-byte
frame and all five relocation sites. The remaining 19 guards cover context
spills, callback exits, pointer addition operand order and return scheduling.

## Verification

Run `python3 scripts/verify-game-attachment-points.py` with the US build.

- The original and raw IDO routines passed 2,048 guest fixtures each.
  The checks cover public memory, argument traces, return value and
  preserved registers. Helpers are modeled.
- The retail dispatcher window at 0x1513D038 passed 1,024 cases per body,
  including removal decisions. The rest of the parent is outside this test.
- SDK32 O0, O2 and O3 each passed 1,536 fixtures with eight negative controls.
  Native testing excludes negative callback indices other than the -1 sentinel.
  The O2 owner exports the descriptive alias.
- The padded object including five neighbors and independent ELF matched
  the baseline. Production preserved all 1,475 object hashes, ELF, map,
  binary and progress.
- All 5,919 converted functions match without drift. The 845 guarded
  functions use 71,823 modifying and 2,851 check-only rows. The
  67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
