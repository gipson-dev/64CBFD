# Region quad vertices - 2026-12-23

func_151A6350 builds a four-vertex quad using the radius and height supplied by the region actor. The upper edge has zero alpha. The lower edge uses the payload alpha. The two texture coordinates along the height come from the payload at +0x114 and its sum with the float at +0x11C. The other coordinate spans 0 to 0x7C0.

## Dispatch and compiler evidence

There are no direct Game calls. The aligned function pointer at decompressed offset 0x22E95C maps to 0x80089E9C, index 32 of D_80089E1C. func_1513DB00 uses actor byte +0x73 and calls through this table at 0x1513DC24. The region spawn request from [Note 3871](3871-game-region-effect-spawn-20261223.md) selects this slot.

The callback accepts a byte pointer and signed view index. Its local typed view keeps the original ABI. Combining each flag clear with the cursor increment reproduces retail's vertex stores. Texture values truncate to signed words before narrowing to halfwords. IDO emits 172 words and seven relocations without new guards. The padded object matches the baseline.

## Verification

Each of retail, relocated raw and padded code passed 1,296 MIPS cases from 0x1513DC00 through the indirect call and return to 0x1513DC2C. Tests used the real buffer helper and memcpy with intercepted allocation. They checked all four views, both buffer halves, allocation failure, fresh and reused buffers, complete vertex bytes, surrounding canaries, actor updates, negative heights and texture wrap. Only the callback window was executed. Rendering was not assessed.

Native 32-bit tests at -O0 and -O2 passed 1,536 cases each and rejected a changed texture span and a reversed horizontal offset.

Production recompiled generated_1D2B10. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. The 93,782 existing guard rows are unchanged. All 5,816 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 235 assembly functions occupy 200,304 bytes, including 96 frames for further caller and ABI review.
