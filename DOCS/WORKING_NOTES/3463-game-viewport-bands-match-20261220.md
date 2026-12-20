# Note 3463 - Viewport bands

## Caller and behavior

The call at 0x15019B30 in `func_150198FC` passes and receives a display-list cursor. The caller now uses Gfx pointers throughout and its object remains byte-identical.

`func_15181EE0` reads a percentage through D_800DDE18 and clamps the scaled value to 0 through 1. A missing pointer or zero amount leaves the cursor alone. The upper and lower fills use the viewport height and complementary proportions. The clipped fill helper can emit zero, one or two rectangles. Textures 1956 and 1957 provide the 30-pixel edges. The horizontal step depends on viewport width and both edges use a vertical step of 546.

## Verification

IDO produced the 256-byte frame and all 484 words directly after relocation. No guards were added. The retail and candidate MIPS runs agreed on all 4,096 cases using the retail clipping helper and controlled texture lookups. Tests compared packet bytes, cursor and lookup arguments. The 32-bit native harness passed 4,096 cases at each of -O0 and -O2. All 77 selected tests passed, including the linked regression in tools 2a7beb3c. Gameplay was not exercised.

Predicted, isolated Make and production ELF SHA-256 agree at `3a77aa0307e85b9930d277731d03f9e5a344e1ba83292ce609e2ae64c9c5574c`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. The linker reordered 14 symbol entries. The symbol definitions were checked against the baseline with the new function size.
