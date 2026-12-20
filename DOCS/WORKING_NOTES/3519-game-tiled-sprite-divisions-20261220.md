# Tiled sprite scale divisions and column width - 2026-12-20

Tools `e0928d0c` preserves the [422-word draft](3517-game-tiled-sprite-clipping-20261220.md) and adds DivisionOwner. The new C uses 4194304.0f for the signed texture steps, divides the short row by the scale unit, uses fullWidth to compute the last column and assigns the bordered short height from firstHeight. It emits all 11 single-precision divisions seen in retail. The frame is 344 bytes and the only relocation remains the texture call at word 270.

| IDO draft | Body words | Direct words | Row branch | Column branch to target |
| --- | ---: | ---: | ---: | --- |
| SpriteOwner | 422 | 189 | 394 | 401 to 163 |
| DivisionOwner | 421 | 200 | 394 | 400 to 160 |
| Retail | 422 | 422 | 394 | 401 to 162 |

The last 20 words of the new body equal retail shifted one word earlier. The isolated linker pads the slot with one zero word. The early texture pointer spill is still present. A standalone compiler probe with `-Wo,-rege,9` put texture and flags in s0 and s1 and matched words 0 through 22, but emitted 418 words and disrupted the inner loop. No compiler flags changed in production.

## Verification

Run both owner builds in WSL before the Unicorn tests. The [caller and link checks](3518-game-tiled-sprite-caller-and-link-20261220.md) now cover both drafts.

```sh
python3 -B -m unittest tools.tests.test_game_tiled_sprite_1509629c_owner tools.tests.test_game_tiled_sprite_1509629c_link tools.tests.test_game_dimension_link_1507c3e0
python -B -m unittest tools.tests.test_game_tiled_sprite_1509629c_owner.SpriteOwner.test_z_trace tools.tests.test_game_tiled_sprite_1509629c_owner.DivisionOwner.test_z_trace tools.tests.test_game_tiled_sprite_1509629c_integration
```

Both drafts passed 4,096 guest comparisons, the 512 caller cases and five boundary cases, both native optimization levels and the mutation checks. All three isolated link tests passed. Each sprite build preserved 18 neighbors and 189,088 protected bytes. The production stub and totals remain unchanged.
