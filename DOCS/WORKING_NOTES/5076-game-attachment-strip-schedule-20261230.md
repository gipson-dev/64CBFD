# Game attachment strip schedule

[drawAttachmentHistoryStrip](../../conker/src/game/generated_1C2C60.c#L976)
is selector 2, symbol `func_15197148`. IDO folds the jump before the
vertex flag store. It now keeps the entry pointer in s0 and white in s1
as retail does. The raw match rose from 186 to 199 of 556 words.
Guard rows fell from 370 to 357 with no new offsets.

## Checks

- Recompiled three owner profiles and compared all 68 neighbors per profile.
  The main compact text differs only inside the strip. All relocation
  records matched. Updated only the two affected hashes in the literal
  manifest. The binding check, padded object and private ELF passed.
- The [strip regression](../../tools/tests/test_game_attachment_strip_15197148_study.py)
  checked 14 setup paths, 16 iteration paths and 288 paired MIPS cases
  through the dispatch caller. Its historical control removes the folded
  jump before reversing the earlier changes.
- A private SDK32 harness compared 4,096 inputs per profile at -O0, -O2
  and -O3 with simulated helpers. Incorrect flag and alpha mutations failed.
- Focused Make preserved all 1,475 object hashes, the ELF, binary, map and
  progress CSV. The complete 67,108,864-byte US image retained SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
- The PC port has separate generated code. No port or Release edits.
