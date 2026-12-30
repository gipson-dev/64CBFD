# Game sky and text registers

| Routine | Direct words before | Direct words now | Guards before | Guards now |
| --- | ---: | ---: | ---: | ---: |
| drawSkyTileBatch (func_15110CFC) | 291 | 341 / 652 | 361 | 311 |
| drawQueuedTextAndIcons (func_15043384) | 320 | 367 / 415 | 95 | 48 |

## Sky tile batch

Testing the face-2 comparison explicitly against zero makes IDO use XOR
and a zero branch at words 304 and 305. The following t6 and t8 assignments
exchange roles. The original 368-byte frame and 16 relocations remain.
The two compiler pool references bind to the existing jump table through
the padder. See Note 3564 for the coordinate and vertex schedule.

## Text queue

The explicit boolean test on the pulse threshold of 64 places the later
temporary registers in retail order. The saved image and drawing state
registers still differ. The 232-byte frame, 65 relocations and queue-first
tick order from Note 4860 are unchanged.

## Verification

Tools commit `91803936` updates the independent schedule checks. Run
`python3 -B -m unittest tools.tests.test_game_sky_batch_15110cfc tools.tests.test_game_text_queue_15043384`
under WSL with the completed US build.

- The sky renderer passed 128 guest cases and matched 1,518,192 bytes of
  vertex and command observations at each of O0 and O2. Both deliberate
  changes to the sky calculation were detected.
- The text queue passed 179 guest cases, both native profiles and the
  mutation controls. The tests checked all three text callers and the
  sky renderer call at 0x151122E8.
- Both padded objects were unchanged including 33 sky and 15 text neighbors.
  The combined independent link matched the 3,208,096-byte ELF. Production
  preserved all 1,475 object hashes, map, binary and progress.
- All 5,919 converted functions matched without drift. The 845 guarded
  functions use 72,081 modifying and 2,851 check-only rows. The complete
  67,108,864-byte US ROM verified against SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Rendering helpers were controlled in replay. No live visual test was run.
