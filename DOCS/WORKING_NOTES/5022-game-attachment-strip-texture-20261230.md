# Game attachment strip texture coordinates

[drawAttachmentHistoryStrip](../../conker/src/game/generated_1C2C60.c#L976)
is selector 2, retail symbol `func_15197148`. Both the opening vertex pair
and each following pair still use V coordinates 0x47C0 and 0x4000 in that
order. Naming the upper value lets IDO keep the lower value in s8 across
the loop, as retail does.

## Matching evidence

The first 247 words and all 13 relocations stayed fixed. Register allocation
changed later in the loop. Eight guard offsets disappeared and three became
necessary, leaving 388 modifying rows and 168 direct words out of 556.
This function still needs guards. No new conversion credit was taken.

The [regression](../../tools/tests/test_game_attachment_strip_15197148_study.py)
checks the previous source form, all 68 neighboring functions, the bound
body, 14 setup and 16 loop paths, mutation controls and 288 guest dispatch
cases. A separate private 32-bit harness compared vertex and display-list
buffers and end pointers against the previous C with stubbed helpers.
All 4,096 cases agreed at each of -O0, -O2 and -O3. Changing either V
coordinate by one failed the comparison.

## Production verification

The three compiler profiles preserved neighboring functions and literal
pools. The private padded object and independently linked ELF were identical
to baseline. Focused Make preserved all 1,475 object hashes, ELF, map,
binary and progress CSV. All 5,919 converted functions match, with no
address drift. The US ROM matched all 67,108,864 bytes with SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The change affects IDO scheduling only. No host-port change or gameplay
claim follows from these tests.
