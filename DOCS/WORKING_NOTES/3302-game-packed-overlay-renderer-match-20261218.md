# 3302 — Packed overlay renderer

The Game owner `conker/src/game/generated_19A8B0.c` replaces the stub for `func_1516D738`. The [callback table](../../conker/asm/data/22FF90.rodata.s) points here at 0x8008B858 and 0x8008C99C. This resolves the source deferral recorded in Notes 1395 and 3085. The upstream origin of the inherited bits remains unknown.

Texture kind 5 selects mode 2. Other kinds select mode 1. A cache miss writes 0x100000 or zero at frame offset 0x5C. On a hit both writes are skipped. The o32 path explicitly reads the guest word 60 bytes below entry SP using the third argument home as its anchor. The helpers inspect the high byte of the sync word. The renderer tests the full word.

IDO emitted 157 words in a 152-byte frame. The 59 checked adjustments include four omitted instructions and 18 rows involving relocations. They fold address calculations and register copies, reschedule the texture arguments and restore the color cache branch delays. All 153 words and 27 relocations match in five layouts. The other 29 functions in the owner retained their identities.

The raw and padded objects each passed 384 differential cases with all instructions visited. The guest checks ran the texture cache, packet writers and render-mode helper. They varied texture kind, cache states, stack seeds and individual color changes. The texture helper's saved return address was checked against each stream's own call site before comparing memory. Lower image selection, submission and final projection were modeled. Native GCC at -O0, -O2 and -O3 passed 512 cases per level using mock graphics commands and explicit inherited input. These checks do not establish gameplay or hardware acceptance.

Private Make and production matched the predicted ELF SHA-256 `95ea60659407dc73834eb83a11c01cb96a9f035ff7f7c3d85889eae928b942f4`. The audit held 5,947 other named routines, 1,454 other objects and 189,088 protected bytes fixed. The recount is 5,265 of 5,526 with 261 remaining and no address drift.
