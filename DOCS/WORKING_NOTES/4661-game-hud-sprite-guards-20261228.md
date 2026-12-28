# HUD sprite renderer guard reduction - 2026-12-28

[drawHudSprites](../../conker/src/game/translation_units/hud_sprites.c#L48) (func_15090630) now needs four guards instead of 17. The [HUD dispatcher](../../conker/src/game_BC510.c#L255) passes the display-list cursor through both sprite passes. The shared HudSprite layout covers six 16-byte records. The two random decisions produce bits 0 and 1 in a 32-bit temporary before the packet byte store.

The separate translation unit lets IDO emit the pulse scales as -0.2f and +0.2f. Make checks their exact pool before binding it to D_8009DD20 through the function override. The original owner still binds its jump table to jtbl_8009DD4C_game.

- IDO emits 195 words, 26 relocations and a 184-byte frame. The remaining edits swap independent address additions at +0xC0/+0xC4 and reverse multiply operands at +0x164 and +0x188. No new guard-free credit.
- The [renderer tests](../../tools/tests/test_game_hud_sprites.py) exercised 324 cases each on retail and raw bound MIPS and at native -O0, -O2 and -O3. All seven renderer and dispatcher tests passed after correcting the dispatcher test double for func_150918EC to return Gfx *.
- Neighboring fitted functions and relocations stayed identical. Of 1,475 objects only game_BC510.c.o changed. Production matched the independent link prediction. Two ELF symbol entries changed order with identical symbol records, string contents and bytes outside those tables. The map, binary and progress CSV stayed identical. Existing owner pointer warnings and duplicate Make recipes remain.
- All 5,919 functions match without drift and the assembly audit covers 132 retained entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

4,967 of 5,919 functions (83.92%) are guard-free, including 4,350 Game, 437 Init and 180 Debugger. The remaining 82,319 rows cover 952 routines (896 Game, 55 Init and one Debugger).
