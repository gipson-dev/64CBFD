# 3262 - Texture strip

## Actor dispatch and geometry

At game_169510.c line 720, `func_1513DB00` selects slot 24 of D_80089E1C at 0x80089E7C. The indirect call at 0x1513DC24 passes an actor and a signed view index to `Vtx *func_151C7E98(u8 *actor, s16 view)` in generated_1F4650.c. The retail range is [0x1F5348, 0x1F5780).

Bit 1 of actor byte 0x196 enables the strip. When bit 2 is set, either linked view mask can admit the current view. A failed allocation returns NULL. A fresh allocation copies the 64-byte template into both banks. The camera projection determines a perpendicular scaled by the signed width at offset 0x30. Zero length produces zero offset. The four vertices use end, start, start and end texture coordinates from offsets 0x110 and 0x114.

## Verification

All 270 words match directly from C with five call relocations and a 136-byte frame. No expected-word guards were added. The 45 other functions in the object and the constant pools stayed fixed. Retail and reconstructed links agreed at five symbol placements.

The guest checks exercised 128 cases through the dispatcher and directly with modeled helpers. Both paths at 0x151C7EC0 skip 0x151C7ED0. The taken branch loads the flags in the delay slot and the other path returns. Tests verify that exact branch sequence and require coverage of the other 269 instructions. Native 32-bit GCC builds at -O0, -O2 and -O3 passed. Six deliberate changes to the enable bit, view mask, texture coordinate, width, vertex flag and fresh allocation check were detected.

The production and isolated builds agreed across 1,455 objects. The image comparison preserved 5,947 other slots and 189,088 protected bytes with no symbol movement. Production ELF SHA-256 `50c3c058dff5a80b033d86db436b0a94c30857e77d2d2b33b3dfaeb330e1616b`.

The PC port configuration lists this routine among stubs. No PC port change or gameplay verification was made.
