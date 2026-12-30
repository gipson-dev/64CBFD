# Game attachment strip vertex setup

[drawAttachmentHistoryStrip](../../conker/src/game/generated_1C2C60.c#L976)
is selector 2, retail symbol `func_15197148`. This continues the
[texture-coordinate pass](5022-game-attachment-strip-texture-20261230.md).

## Compiler scheduling

Compute the opening alpha from the unsigned mark in two steps and bias
the previous phase before shifting it. A byte phase plus 256 is in
256..511, and shifting by six gives 16384..32704. Both fit the signed
16-bit texture coordinate. In the loop, multiply the byte mark directly
by the signed lifetime and test the decremented ring index explicitly
against zero before wrapping. The formula and branch decisions are unchanged.

The loop now carries phase in t0 and loads the 36-byte record stride in
t1, matching retail. The camera pointer relocations move from words 46
and 48 to 45 and 47. All 13 relocation targets and seven call positions
are preserved. Of 556 words, 181 match directly. The change removes
42 old guard offsets and requires 29 others, reducing the total by 13.
The remaining 375 guards still contribute to the linked match.

## Verification

The [regression](../../tools/tests/test_game_attachment_strip_15197148_study.py)
checks the earlier source control and all relocation changes. The symbolic
comparison passed 14 setup and 16 loop paths, including mutation checks.
The dispatcher passed 288 paired MIPS cases. A private SDK32 harness
compared vertex buffers, display lists and end pointers in 4,096 cases
at each of -O0, -O2 and -O3. Changing the shift to five or zeroing the
opening alpha product failed the comparison. Helpers were simulated.
The changes target IDO scheduling. No host-port change was needed.

All three IDO profiles preserved the other 68 functions and literal pool.
The private padded object and linked ELF were identical to baseline.
Focused Make preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. Eleven regressions passed. All 5,919 converted functions
matched without address drift. The 67,108,864-byte US ROM matched retail
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
