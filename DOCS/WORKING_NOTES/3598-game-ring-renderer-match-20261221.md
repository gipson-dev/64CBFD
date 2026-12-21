# Ring renderer

## Callback and behavior

`Gfx *func_150C8DB8(Gfx *dl, RingDraw150C8DB8 *effect, void *context)` replaces the placeholder in `generated_F5800.c`. The US callback pointer is at ROM 0x230964 (0x8008BEA4). No direct JAL was found. The record shares the updater prefix, two frame buffers at 0x54 and the direction table at 0x360 with the existing ring routines.

The renderer loads a mip chain and palette, projects each profile point onto texture coordinates and applies the color from `func_150CCD90`. Outside the squared-distance limit it suppresses profile height and alpha. Each segment connects two five-point profiles with eight triangles. The last segment closes the ring by repeating direction zero. The alternate decompilation misidentifies floating-point coordinates as integers. This implementation uses the retail instructions and SDK graphics macros.

## Matching evidence

IDO -O2 -g3 emits a 440-byte frame and 763 words. Direct binding matches 276 at the same position. The regression derives 358 ledger entries from the compiler output. These rebind literals to D_800A052C, restore the first profile's vertex address calculation, reschedule branch delays and normalize register and stack allocation. Four words are inserted in that process. The 3,068-byte linked slot at ROM 0xF6268 matches SHA-256 `83fa362c9297bb22fc582f24f0d28fa6ce2f9d32df883ba3dce4126de63413f2`.

The three existing updater constants occupy the first twelve bytes. Fourteen renderer floats replace the prior alignment word and extend the pool to 80 bytes including final padding. The pool checker verifies both versions and pins the two consumers. The updater's compact code and relocations stayed identical. All 18 neighboring functions were preserved.

Independent prediction, mirrored Make and production agree at ELF SHA-256 `0305b9ab94899fe6f51e945c5ca6add5273a84cf86b504cfbf24156ea870b5bb`. All 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes were preserved. Production reports zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_ring_draw_150c8db8` on Linux with a built US checkout, Unicorn, MIPS binutils and 32-bit GCC. Retail and direct IDO agreed across 1,024 synthetic cases with 41,344 helper events. Coverage reached 657 of 767 words. The test checks both frame buffers, the display list, the cursor and record. It rejects individual byte corruptions at all 80 pool positions.

Native C matched 3,198,336 bytes across 128 cases at -O0 and -O2 with undefined behavior traps. Changing the distance cutoff, render mode or palette address broke parity. Helpers are modeled. Live gameplay and rendering remain untested.
