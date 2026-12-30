# Game attachment strip material setup

[drawAttachmentHistoryStrip](../../conker/src/game/generated_1C2C60.c#L976)
is selector 2, retail symbol `func_15197148`. This follows the
[vertex setup pass](5024-game-attachment-strip-vertex-20261230.md).

## Material loads

Copy the width and height into the local material before copying the
texture word. The fields come from the same preset, and the material still
points to the local texture word when the renderer receives it. IDO now
uses t7 for the texture and t9 for the preset byte at +0xA. Their loads
at words 56 and 57 and stores at 64 and 65 match retail directly.

Only 14 words changed, all between indices 54 and 76. No new guard offsets
were needed. All 13 relocations stayed fixed and 185 of 556 words now
match directly. The other 371 still use modifying guards.

## Verification

The [regression](../../tools/tests/test_game_attachment_strip_15197148_study.py)
checks all four new direct words, the historical source control, 14 setup
paths, 16 loop paths and 288 paired MIPS dispatch cases. A private SDK32
harness checked the material fields at the helper call as well as the
vertex buffers, display list and return pointer. All 4,096 cases per
profile passed at -O0, -O2 and -O3. Substituting either dimension for
the other failed the check. Helpers were simulated.

Three IDO profiles preserved the other 68 functions and the literal pool.
The private padded object and ELF matched baseline. Focused Make preserved
all 1,475 object hashes, ELF, map, binary and progress CSV. Eleven regressions
passed. All 5,919 converted functions match without address drift.
The 67,108,864-byte US ROM matched retail with SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.

## Trail update follow-up

For `func_1519A9A4`, loading the cursor separately in the fade branches
recovered one of the two missing words near the texture loop but produced
710 words overall instead of 709 and disturbed earlier code. The trial
remains private. Check the child setup's hoisted D_800A4AA0 address and
the fade loop together before changing that routine.
