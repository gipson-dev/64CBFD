# 3265 - View matrices

## Actor draw lists

`func_15019130` calls `void func_15113218(void)` before drawing. Its declaration in game_45B80.c now agrees with the definition. The caller object rebuilt identically. The recovered function in generated_13D350.c occupies ROM [0x1406C8, 0x140A74).

The outer loop includes the last view and skips inactive views. Each four-byte draw item identifies a 0xA0-byte record. Flag bit 0 selects the reset helper. Kind 3 skips the item, lower kinds use the record transform and kinds 101 through 124 select actor slots 1 through 24. A parent supplies the translation when present. After the vertical adjustment, the function truncates the three coordinates into the record. Other kinds use the current page's fallback matrix. Helpers can change the page before matrix conversion.

## Verification

The early continue for inactive views reproduced the final six register choices. The 216-byte frame, all 235 words and 28 relocation sites match without new guards. The neighboring draw routine retains its original byte stride. All 33 other functions and the constant pools remained unchanged. Five independent link comparisons passed.

Guest checks compared retail, raw, compact, padded and linked versions in 128 scenarios. All 232 reachable words executed. Indices 67, 73 and 141 follow unconditional branches and duplicate delay-slot instructions. The native 32-bit tests compared modeled helper calls, matrix translations, output slots and coordinate writes at -O0, -O2 and -O3. Six mutations were caught.

Production Make reproduced the predicted ELF across 1,455 objects. All 5,947 other slots and 189,088 protected bytes stayed fixed with no symbol reordering. ELF SHA-256 `97a26ccab54599491fba20e97ecc486ae64131462582bff86db14e2a838909ae`. The sibling port references this routine in recomp_scene. No port change or visual gameplay validation was made.
