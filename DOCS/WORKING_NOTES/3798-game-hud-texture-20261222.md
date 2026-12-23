# HUD texture and palette setup - 2026-12-22

All three direct calls come from func_150918EC. The first two pass variant 0 and the third passes 1. Each supplies the current display-list cursor and the address of the ready byte at stack offset 0x217. No aligned pointer to this routine appears in the retail image.

The loader clears the ready byte before requesting resource D_D16 plus the variant. A result of 0x80000000 leaves the cursor and buffer unchanged. Success appends eleven commands and marks the texture ready. The SDK gDPLoadTextureBlock_4bS macro supplies zero DXT and encodes the 64 by 64 tile bounds in quarter texels. The 16-entry RGBA16 palette follows the CI4 pixels at byte 0x800.

IDO emits 96 exact words, a 32-byte frame and three relocation bindings. Both raw and padded MIPS passed 1,024 cases at each of four entries, including all three caller fragments. A resource lookup hook checked all four arguments and the cleared flag. Checks covered the complete output, adjacent bytes and cursor. Native SDK32 tests ran 65,536 cases each at -O0 and -O2. Both detected changes to the failure sentinel, palette offset and palette count. The resource manager and GPU were outside these tests.

The frozen 541-slot inventory has 303 assembly entries covering 248,420 bytes with 168 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,748 converted functions matched with zero address drift. Of these, 4,017 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
