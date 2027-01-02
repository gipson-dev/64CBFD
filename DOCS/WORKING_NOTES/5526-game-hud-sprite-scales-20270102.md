# HUD sprite scales

[drawHudSprites](../../conker/src/game/translation_units/hud_sprites.c#L48)
(`func_15090630`) now emits all 195 words directly with 26 relocations.
Both sprite passes use a 16-bit first-draw flag. Its only assigned values
are zero and one. The first pass computes the horizontal scale, then
reuses the wave sample for the vertical scale. Both use the original
sample. The helper calls, texture selection and timer clamp stay in order.

The [IDO check](../../scripts/verify-ido-store-order.py) reverses each
multiply independently. X changes only word 89 and Y only word 98.
Reversing both recovers the two former guard inputs. Restoring the
32-bit flag and distinct scale locals grows the frame from 184 to 192
bytes and changes ten stack-related words.

The [HUD tests](../../tools/tests/test_game_hud_sprites.py) compare
the bound compiler output directly with retail. They cover 324 guest
cases and the same cases at three native optimization levels. The Make
pool check binds the four constant references to `D_8009DD20`.
The fitted owner is identical. The private link preserves the ELF,
binary and map after normalizing the private input and output paths.
The production rebuild preserves all 1,502 tracked object hashes.

Direct matches reach 5,219 of 5,919. Game has 4,584 direct and 662
guarded functions. The ledger contains 64,856 rows across 700 functions.
