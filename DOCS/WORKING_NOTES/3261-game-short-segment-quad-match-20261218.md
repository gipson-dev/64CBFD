# 3261 - Short segment quad

## Entry and geometry

`func_1513DB00` at game_169510.c line 720 selects slot 4 of D_80089E1C at 0x80089E2C. The indirect call at 0x1513DC24 passes the actor in the delay slot. The restored `Vtx *func_1514A6A0(u8 *actor, s16 view)` in generated_176A00.c covers ROM [0x177B50, 0x17800C).

Allocation failure returns NULL. On fresh allocation the routine copies a 64-byte template to each vertex bank. It interpolates the endpoint using the float at actor offset 0x30. When squared distance falls below the square of the field at 0x4C, it adds delta times (1 − length / field) to the direction used for the cross products. The endpoint stays fixed. The camera position comes from D_800DBFF0[view].unk2F8. The routine scales the perpendicular to signed half-width, handles zero length, reverses the offset at the far end and clears all four vertex flags.

The short-segment adjustment can survive normalization through float rounding. For start (0,0,0), end (1,0,0), camera (0,0,13), half-width 2 and threshold 64, the first Y truncates to 1. Removing the adjustment yields 2.

## Matching and checks

The 200-byte frame and five relocations match. IDO places 292 of 303 words correctly. Eleven expected-word guards move the two independent float stores from indices 93–94 to 103–104 across arithmetic and two NOPs. Index 98 stays a NOP. The intervening instructions neither overwrite f20 or f22 nor access memory or branch. The permutation preserves every instruction. The pool manifest updates only the target identity. All 35 neighboring functions and 80 pool bytes remain fixed.

Guest tests exercised all 303 words through dispatch with modeled allocation and copies, 128 cases per variant. Native 32-bit GCC checks covered -O0, -O2 and -O3 and caught six mutations. The endpoint quad tests cover fresh and cached banks, four views and both direct and dispatched calls. Isolated and production Make checks covered 1,455 objects, 5,947 other slots and 189,088 protected bytes with no symbol reordering.

Production ELF SHA-256 `268bc1a04da9735d65bcab663f6bf2c64fba36c96446f973768bb401b996b605`. Total **5,225 / 5,527 (94.54%)**. Game **4,552 / 4,854 (93.78%)**. The sibling PC port already lists the routine. No port edit or gameplay validation.
