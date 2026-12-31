# Horizontal attachment strip scheduling - 2026-12-31

[drawHorizontalAttachmentStrip](../../conker/src/game/generated_1CA420.c#L400)
(func_1519D9F4) draws selector 3 using the particle history.
The current sample now computes width X before width Z. Two IDO-only
labels separate endpoint selection, sample loading and vertex color
setup. This removes the previous unconditional jump to the next line.
The sample base, 36-byte stride and width floats now occupy their retail
registers. Direct output increased from 326 to 361 of 512 words.
The remaining 151 guards cover fade temporaries, vertex scheduling
and texture seam handling.

## Verification

- The [renderer study](../../tools/tests/test_game_horizontal_strip_1519d9f4_study.py)
  validates each guard and relocation, the 200-byte frame layout, seven
  calls, path equivalence and 11 negative controls. The dispatcher at
  0x15147C4C passed 288 paired cases. A separate interpreter compared 256
  cases and visited 511 words per stream. Word 182 remains bypassed.
- The [Note 3495](3495-game-horizontal-strip-guarded-match-20261220.md)
  native harness used the current fade field names. Each of -O0, -O2
  and -O3 passed 256 fixtures and all seven mutations failed at -O2.
  Helpers were modeled. No hardware or gameplay validation.
- All 22 raw neighbors and the complete fitted object were unchanged.
  The particle producer passed 16 paired cases. Production preserved
  all 1,475 object hashes, ELF, map, binary and progress CSV. All
  5,919 linked functions match with zero drift. The ledger has 66,640
  modifying rows and 2,704 checks. The full 67,108,864-byte US ROM
  matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
