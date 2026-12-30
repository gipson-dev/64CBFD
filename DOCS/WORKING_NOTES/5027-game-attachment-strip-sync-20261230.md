# Game attachment strip sync setup

[drawAttachmentHistoryStrip](../../conker/src/game/generated_1C2C60.c#L976)
is selector 2, retail symbol `func_15197148`. This continues the
[material pass](5025-game-attachment-strip-material-20261230.md).

## Profile pointer

Initialize the local sync byte on successful vertex allocation before
computing the eye pointer. The byte first escapes at the material call.
The profile load at word 50 now matches retail directly. IDO changed
only words 41 through 53. Within those 13 words, 12 existing guard
offsets need new expected instructions and one guard disappears. No
guard offsets were added. The camera HI16 and LO16 move from words
45 and 47 to 47 and 48, with the same symbol. The other 11 relocations
are unchanged. The strip matches 186 of 556 words directly.

## Verification

The [attachment regression](../../tools/tests/test_game_attachment_strip_15197148_study.py)
checks word 50, the historical source control, relocation positions,
14 setup paths, 16 loop paths and 288 paired MIPS dispatch cases.
A private SDK32 harness checked 4,096 inputs at each of -O0, -O2 and -O3.
It compared the material, vertices, display list and return pointer.
Both incorrect dimension controls failed. Helpers were simulated.

Three IDO profiles preserved all 68 neighboring functions and the
literal pool. The private padded object and ELF matched baseline.
Focused Make preserved all 1,475 object hashes, ELF, map, binary
and progress CSV. Eleven strip and trail tests passed. All 5,919
converted functions matched without drift. The 67,108,864-byte US
ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

## Rejected trail variants

A private pointer-argument trial for `func_1519A9A4` combined with
explicit child scan comparisons produced 709 words and aligned the
first child random call at word 482. Even the best follow-up setup
needed 318 differing words including relocations, compared with the
installed 306. The production interface and the existing fade loop
remain unchanged.
