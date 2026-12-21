# Reflected viewport overlay match

## Caller and behavior

The four retail calls at 0x15181044, 0x151810F8, 0x151811F8 and 0x15181214 belong to one caller, `func_15180580`. Its production placeholder is unchanged. The recovered routine accepts a display-list cursor, output size, texture size, two floating-point gaps and a view index. It emits four reflected rectangles and returns the cursor advanced by 12 Gfx entries. The low five bits of the scaled origin compensate for subpixel positioning.

## Compiler and stack layout

[Note 3582](3582-game-reflected-overlay-candidate-20261220.md) recorded a 614-word candidate. Computing Y before X, spelling out center-relative edges and narrowing the unsigned texture step to 16 bits recovered the 633-word layout with a 216-byte frame. Positive X spills at word 28 and the next three floating-point spills are at 274, 281 and 283.

617 words match directly. IDO placed seven temporary words at stack offsets 0, 4, 8, 64, 68, 72 and 76. Retail uses 4, 8, 64, 68, 72, 76 and 80 respectively. The test derives all 16 guards from the compact object. They change only memory offsets, including stores on both paths of a branch. The object retains the original instruction order and arithmetic.

## Verification

Tools commit `b5d45863` tests the installed source. Run `python3 -B -m unittest tools.tests.test_game_overlay_1517fb9c` with the built US checkout, Unicorn and 32-bit GCC. All 1,024 cases agree across retail MIPS, compact IDO, an independent fixed-point calculation and native C at -O0 and -O2. Checks include clipping, texture steps, packet order, output bounds and the returned pointer. Reversing the first S step changes the first packet sequence. No rendered frame was tested.

The padded object and production ELF match all 2,532 bytes at ROM 0x1AD04C, SHA-256 `2fab0024727297ecf928760e1b574788adec488a4fc75f4f7818bfc0645c2be6`. All 27 neighbors stayed unchanged. Independent prediction, isolated Make and production agree at ELF SHA-256 `c658659629cc6298605ad7bcbec4c6fadba23a19b5e30bd017ef91484c7a2dcb`. The checks preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. No symbols moved. Production reports 5,470 / 5,510 exact with zero drift and 40 remaining Game differences.
