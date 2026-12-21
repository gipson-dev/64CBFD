# Reflected viewport overlay candidate

## Scope

`func_15180580` calls `func_1517FB9C` at 0x15181044, 0x151810F8, 0x151811F8 and 0x15181214. These are four sites in one caller. The caller uses the pointer returned in v0. The candidate takes a display-list cursor, output size, texture size, two floating-point offsets and a view index. It appends four mirrored texture rectangles in 12 Gfx entries using the SDK scissoring macro.

## Reproduction

Tools commit `999e08e8` contains the candidate in `tests/fixtures/overlay_1517fb9c_candidate.inc`. From a built US checkout with Unicorn and 32-bit GCC, run `python3 -B -m unittest tools.tests.test_game_overlay_1517fb9c`. The test compiles a temporary copy of the owner using its Make flags. Production still contains the placeholder.

All 1,024 cases agreed across retail MIPS, the IDO candidate, the independent fixed-point calculation and native C at -O0 and -O2. The checks include packet order, texture origins, signed derivatives, clipping, the returned cursor and buffer canaries. Reversing the first S step changes the packets. No rendered frame was tested.

## Remaining work

The fixture emits 614 words with the correct 216-byte frame. Retail has 633 words at ROM [0x1AD04C, 0x1ADA30). Its SHA-256 is `2fab0024727297ecf928760e1b574788adec488a4fc75f4f7818bfc0645c2be6`. The first coordinate divergence occurs at word 21. Retail spills the positive X origin to sp+0x54 at word 28, then stores three more float temporaries at words 274, 281 and 283. The candidate only spills the positive Y origin at word 43. Changing assignment order, coordinate casts and texture-step types failed to recover the schedule.

Investigate live ranges across the first two macro expansions. Once the object matches, check all neighboring functions, the isolated link and the production ELF before awarding credit. The production count stays at 5,468 / 5,510 with 42 differences.
