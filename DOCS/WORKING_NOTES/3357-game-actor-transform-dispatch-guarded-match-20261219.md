# Note 3357 - Actor transform dispatch

Both calls in `func_1502BD84` pass the actor slot and a mode flag. The first requests one matrix. The second passes the transform to the pose builder recovered in Note 3356. The recovered function restores zero scales, checks visibility and constructs a local transform or inherits the selected parent joint. Attachment bit 2 normalizes the inherited axes before scaling. Bit 4 selects local rotation with parent translation.

IDO emits the 200-byte frame and 335 instructions. 294 match directly. The 41 guards cover owner checks, delayed matrix stores, parent registers and cursor updates. The padder rejected stale input at +0x54 and a stale relocation at +0x4DC. Seven link placements passed. All 37 neighboring functions retained their text and bindings.

Retail, unguarded and guarded MIPS agreed across 2,048 cases entered through the two caller sites with five controlled helpers and 28 call sequences. Native 32-bit GCC at O0 and O2 reproduced 212,992 bytes per run. Mutations to normalization, count, offset and lift were detected. These tests do not establish live rendering behavior.

The independent prediction includes the slot, its symbol size and a rotation of three symbol entries and their strings (D_80096EFC, func_1505E874 and D_800A0B5C). Both Make builds matched ELF SHA-256 `9d15cbbb7bbe0d1380e8fd88d88826cb5ad2e782dc27dca940b0e56860a7ff60`. All 5,947 other functions and 189,088 protected bytes stayed fixed.

Total 5,319 / 5,526 (96.25%). Game 4,646 / 4,853 (95.73%).
