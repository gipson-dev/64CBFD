# Note 3345 - Quad batch renderer

`func_15018E88` and `func_15018F08` pass the display list cursor by address for passes 1 and 2. The renderer drains the position queue, then processes up to four quads per vertex load. The second vertex flag selects the pass. The first selects the texture. A mask tracks skipped and completed quads while the renderer searches for more draws using the same texture. Each emitted pair of triangles clears the four flags.

## Match

The 80-byte frame and 427 words come from C. IDO emits 414 matching words directly. Two guards swap independent accesses to the pass argument and batch index at stack offsets 84 and 72. Eleven rename temporary registers for the final geometry mode and pipe sync. No words are inserted or removed. All 18 relocation sites passed seven link placements. The padder rejected a wrong expected word and an unexpected relocation at +0x634.

## Verification

The unguarded candidate and retail agreed in 2,048 MIPS cases with controlled helpers and another 2,048 using retail helpers with an empty position queue. Each set produced 1,701 nonempty command streams and 347 empty results. Native 32-bit O0 and O2 replayed the controlled fixtures with process-specific addresses normalized. Mutations to pass selection, triangle order, texture load height and the enable gate were detected.

Retail reads the next texture flag before checking the cursor limit when a partial batch is exhausted. Fixtures reserve a spare quad. This does not establish safety at the end of a full allocation. The callers use a legacy void pointer cursor. No live rendering test was performed.

The independent prediction, private Make and production Make agree on ELF SHA-256 `541818db63b962a96666a529cf2799c8b67b3cd81665648ca1191e35b72fdd32`. The only changes are the function slot and its symbol size. All 5,947 unrelated functions and 189,088 protected bytes stayed fixed.

Total 5,307 / 5,526 (96.04%). Game 4,634 / 4,853 (95.49%).
