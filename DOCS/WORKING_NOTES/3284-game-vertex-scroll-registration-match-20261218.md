# 3284 - Vertex scroll registration

## Behavior

`func_1500FF9C` calls this routine at ROM offset 0x3D464 with the selected ID, mode zero, step 0xAD and radius 0x75. The callback rejects a second registration and returns null if the 20-byte allocation fails. Retail publishes the record before looking up the two vertex runs.

The first display list uses the caller's ID. The second uses `D_800917B8`. Each nonempty run stores its count, start index and original texture coordinates for `func_1510C8A8`. Empty runs have null pointers and retain unwritten count and start bytes. Retail assumes later coordinate allocations succeed. No new allocation failure handling was added.

## Verification

The Init allocator returns its address in a signed 32-bit word. The final C declaration matches that interface. The corrected source reproduced the same code as the earlier pointer-return draft. IDO emits all 255 words in a 64-byte frame. Eight guards permute the scroll parameter loads and stores and the first display list address setup. The high relocation moves from word 25 to 36. All 21 relocations passed five link layouts. All 13 neighbors stayed unchanged.

The ROM, raw C object, padded object and private Make image agreed across 102 cases covering all 255 instructions. Native 32-bit GCC passed at -O0, -O2 and -O3 and rejected four mutations. The tests model both providers. The C placeholder for `func_1510BF60` still returns zero, so these checks do not establish scrolling in a native game.

Private and production Make matched the independent ELF prediction. All 5,947 other named functions retained their addresses and bytes. All 1,454 other objects and 189,088 protected bytes stayed unchanged. ELF SHA-256 `c0aae1b9cd1573a1c889d96fd6d2e11ec52d3b30ffba1609a6ac0a812a744855`.
