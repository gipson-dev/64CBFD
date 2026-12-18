# 3310 — Shared actor resources

`conker/src/game/generated_AEB40.c` now implements `void func_15084558(struct127 *actor)`. The matching declaration in `game_83300.c` replaces a provisional integer return type. Recompiling that caller produced an identical object.

The function saves the resource list and count before calling `func_1508434C`. It scans 25 actor slots, skipping the owner, inactive slots, ID 255 and type 2. Sharing an ID, a primary allocation or a secondary allocation suppresses the corresponding release. A primary release clears all matching pointers across 187 entries. The last three tables use the owner's ID. The prior-ID walk has no observable effect in retail.

IDO emitted 273 words with a 144-byte frame. Eleven expected-word guards schedule the secondary call, restore its null branch delay slot and adjust branch offsets. Twelve more preserve the retail table labels at offsets 4, 8, 12 and 748. A boundary test caught incorrect HI16 carry pairing when the base symbol was reused. The corrected object matches all 274 words and 40 relocations in nine link layouts, including four carry boundaries. The other 30 object functions are unchanged.

The 512 guest cases covered every instruction. Raw and padded code matched retail callback arguments, table snapshots and writes. Independent 32-bit GCC builds at -O0 and -O2 reproduced the snapshots and call sequence. Helpers were simulated. Gameplay and 64-bit pointer portability remain unverified.

Private Make and production reproduced ELF SHA-256 `f6ceedca6c7a4a636abce884170990a2dd5fb40f51857b986bf19582e5bd5698`. Five symbol table positions moved. All 5,947 other named functions retained their addresses and bytes. The 1,454 other objects and 189,088 protected data bytes were unchanged.
