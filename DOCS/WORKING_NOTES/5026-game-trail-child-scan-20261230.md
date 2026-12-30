# Game trail child scan

[updateTrailSegmentsAndEmitChildren](../../conker/src/game/generated_1C2C60.c#L2417)
is timer action 0, retail symbol `func_1519A9A4`. This follows the
[collision pass](5019-game-trail-collision-setup-20261230.md).

## Ten direct words

Initialize distance beside the ring index immediately before scanning
for the child position. Declaring the target after the index puts its
store and reload at sp+0xD4. These two instructions and eight setup
instructions now match retail directly. The only raw changes are words
347 through 352, 354, 355, 357 and 365. All ten corresponding rows were
removed without adding or rewriting any other guards.

The routine now matches 403 of 709 words directly and still needs 306
guards. Its 528-byte frame, 33 relocations and 19 direct calls are unchanged.

## Verification

The [MIPS regression](../../tools/tests/test_game_trail_update_1519a9a4_study.py)
checks the complete direct range from word 333 through 371 and 512 paired
dispatch cases. The [native test](../../tools/tests/test_game_trail_native_1519a9a4_study.py)
ran fixtures at -O0, -O2 and -O3. The existing scan-miss limitation remains.
Retail can consume unwritten position and direction vectors on a miss.
Those cases run only in the MIPS tests. No gameplay or hardware test was run.

All three compiler profiles preserved the other 68 functions and literal
pool. The private padded object and linked ELF matched baseline. Focused
Make preserved 1,475 object hashes, ELF, map, binary and progress CSV.
Eleven strip and trail regressions passed. All 5,919 converted functions
match without address drift. The 67,108,864-byte US ROM matched retail
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

## Remaining scheduling issue

In a private compile, passing D_800A4AA0 as a pointer moved its address
load to the child call, but left the body at 707 words. Loading the ring
cursor in both fade branches raised that to 708 and grew the frame to
536 bytes. Neither change was adopted. The shared signature is unchanged.
The texture loop still starts two words early in the raw compiler output.
