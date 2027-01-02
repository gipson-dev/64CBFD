# HUD extent operand order

At 38e72201b, [drawHudSprites](../../conker/src/game/translation_units/hud_sprites.c#L80)
has two guards. Reversing either or both outer multiplications is exhausted
for the current IDO 5.3 profile. All four standalone compilations emitted
identical text and the same 26 relocation bindings. Each produced 195 words
with a 184-byte frame. The only differences from the retail instruction
order after binding are the two mul.s operand pairs.

| Word | IDO | Retail |
| --- | --- | --- |
| 89 | 46024282 | 46081282 |
| 98 | 46022182 | 46041182 |

To reproduce, use the sprites command from
`make -Bn build/src/game_BC510.c.o` in conker. Compile separate copies
with size on the left or right of the parenthesized factor for each axis.
Compare the function text and relocations using tools/pad_generated_object.py.
Keep the literal pool check from the HUD test.

Adding two unused f32 locals after size raised the frame to 192 bytes.
Words 0, 16, 17, 51, 99, 106, 125, 127, 141 and 194 changed in addition
to the two existing differences. Screen frame size before interpreting
temporary-variable experiments. Batched trials of scale temporaries,
coordinate ordering and compound multiplication found no direct match.
Their scores ignored literal-load offsets at words 40 and 42 because
batched functions share a pool. Only standalone comparisons count here.

All four tests in `python3 -B -m unittest tools.tests.test_game_hud_sprites`
passed under WSL. The separate IDO -S diagnostic failed in ugen, so the
comparison uses object code. No production changes or matching credit.
