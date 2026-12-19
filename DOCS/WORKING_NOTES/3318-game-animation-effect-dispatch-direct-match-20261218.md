# 3318 — Animation effect dispatch

Command 0x82 enters `func_1507342C` through the table at 0x800863FC. Slot 0x80086604 and the indirect call at 0x1506AEC0 in `func_1506AD30` match retail. The four calls to `func_15073118` identified in Note 3317 now execute in the recovered C. All 13 outgoing call sites and their four providers match.

Mode zero can aim at the camera after a successful query and a random draw below 200 out of 1,000. Retail assumes nonzero horizontal distance for the directed shot. Modes one and three draw three spread values each, using unsigned remainder before signed subtraction. Mode two creates type 53. The jump to finishAim preserves the compiler's branch delay slot.

IDO emitted all 303 words directly with a 152-byte frame and 59 relocation sites. Five paired link layouts passed. No word guards were added. All 327 neighboring functions stayed unchanged.

The 1,024 guest cases reached 302 words. Word 129 duplicates the store at word 76 in a branch delay slot. Native i386 GCC at -O0 and -O2 reproduced 143,360 bytes of observations including helper arguments, random draw order and actor state. Helpers were simulated. Gameplay remains unverified.

The prediction, isolated Make link and production ELF share SHA-256 `8e23401f225188b641bd75a80b216d545bf651bdba4d93c74452bef0eba7412a`. The symbol table moved 52 entries. All 5,947 other checked routine slots and 189,088 protected data bytes stayed unchanged. All 765 tests passed.
