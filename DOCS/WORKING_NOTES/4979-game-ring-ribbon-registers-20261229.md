# Game ring ribbon registers

The native name for `func_151A3BE4` is `drawCameraFacingRingRibbon`.
The renderer connects samples from the live ring and preserves texture seams.
See Note 2502 for the original recovery.

## Register allocation

Comparing the negative-index test explicitly against zero keeps the same
wrap condition. IDO rotates t5 through t9 across 184 words in the geometry
loop. Inverting that rotation at zero-based words 211 through 600 restores
the original compiler fingerprint. All 14 relocations match. The 619-word
function keeps its 296-byte frame and needs 335 guard rows, down from 357.

## Verification

Run `python3 -B -m tools.tests.game_ribbon_renderer_151a3be4_schedule SOURCE COMPACT PADDED`
with the generated_1D0840 owner and its IDO and padded objects before Make
removes the compact intermediate.

- Retail, raw and padded streams each passed 1,052 renderer cases and
  2,048 dispatcher cases. The dispatcher, vertex allocator and memcpy
  executed all 52, 52 and 11 words respectively. Graphics services and
  deeper allocator calls use hooks. This is not a visual test.
- Both native profiles passed 992 cases each. All 13 mutation controls failed
  as expected.
- The padded owner with 22 neighbors and independent linked ELF matched
  the baseline. Production preserved 1,475 object hashes, map, binary,
  ELF and progress. All 5,919 converted functions match without drift.
- The 845 guarded functions use 72,037 modifying and 2,851 check-only
  rows. The complete 67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
