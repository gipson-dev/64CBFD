# Game attachment history registers

[drawAttachmentHistoryStrip](../../conker/src/game/generated_1C2C60.c#L975)
(`func_15197148`) draws selector 2's camera-facing strip. The saved
history path now tests the wrapped index explicitly. IDO matches
163 of 556 words directly and keeps the 312-byte frame and 13
relocations. See [Note 3494](3494-game-attachment-strip-guarded-match-20261220.md)
for the initial recovery.

## Verification

Run `python3 -B -m unittest -v tools.tests.test_game_attachment_strip_15197148_study`
under WSL with Unicorn available. Reversing later adoptions in the old
test changed the schedule of func_1519C56C. The regression now compares
the complete current owner before and after just the wrap-test edit.
The previous function fingerprint is pinned. All 68 neighbors,
symbols and relocations are unchanged.

- The path comparison passed 14 setup and 16 loop paths and rejected
  12 mutations. The dispatcher passed 288 cases with modeled helpers.
- A private 32-bit native harness passed 272 cases at O0, O2 and O3.
  Five controls changed the count gate, phase, vertex flag, material
  byte or initial width. Each failed as expected.
- The padded owner and independent ELF matched the baseline from
  Note 4983. Production preserved 1,475 object hashes, the ELF, map,
  linked binary and progress. No host gameplay or hardware test ran.
- All 5,919 converted functions match without drift. The 845 guarded
  functions use 71,983 modifying and 2,851 check-only rows. The
  67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
