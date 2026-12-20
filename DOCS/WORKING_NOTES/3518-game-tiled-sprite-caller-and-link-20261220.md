# Tiled sprite draw callback and isolated link - 2026-12-20

Tools `48a113da` checks the [current private renderer](3517-game-tiled-sprite-clipping-20261220.md) through the retail draw callback. A scan of aligned Game words found a single direct JAL to `func_1509629C` at `0x15169C48`. The production bytes for `func_15169A48`, `func_15094F70`, `func_15095060` and `func_150950D4` agree with the US image.

## Caller comparison

The Unicorn run executes those routines with retail and draft renderer bodies. The combiner, render-mode setter and asset address resolver are controlled. The callback arguments, texture descriptor sequence, load count, cursor, packet buffer and texture globals agree across 512 draws covering 64 flag combinations and eight format and size pairs. Each implementation issued 2,688 loads across those draws. An independent calculation checks each tile index and dimensions. The test checks for writes past the returned cursor. Two zero-scale cases return immediately and three empty-extent cases add no tiled commands. Dropping the full-row height restore at word 390 fails the descriptor check.

## Isolated link

The actual generated_C1D70 recipe runs its paired UV pass for func_15094AB8. The linked renderer reproduces the unguarded 422-word draft, with the texture call at 270 and 189 words matching retail. All 18 neighbors and 189,088 protected bytes are unchanged. A shared helper checks the predicted ELF including symbol metadata. Both the sprite and dimension link tests passed after extraction.

Run the [owner build](3516-game-tiled-sprite-owner-20261220.md) first. Run the two link tests under WSL and the caller test using Windows Python with Unicorn.

```sh
python3 -B -m unittest tools.tests.test_game_tiled_sprite_1509629c_link tools.tests.test_game_dimension_link_1507c3e0
python -B -m unittest tools.tests.test_game_tiled_sprite_1509629c_integration
```

The early texture spill and outer loop remain unresolved. This verifies the private candidate only. No production source or totals changed.
