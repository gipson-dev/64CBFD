# Paired trail and burst effects - 2026-12-22

Both functions in game_2062D0.c submit a localized trail to func_15153F18 and a burst to func_15150178. Each call takes separate angular and position pointers eight bytes apart. The second request reads the point again after the trail call. The existing trail layout now uses struct17 for its three floats. The caller declaration in game_981E0.c passes an opaque context pointer, byte selector and byte channel followed by a word request.

The direct calls to func_151DC260 are at 0x15071BDC and 0x15194298. Those to func_151DC484 are at 0x15071B00, 0x15071BFC and 0x1519427C. Neither function has an aligned pointer in the decompressed image.

Both 184-byte frames and all 12 relocation bindings per routine match. IDO emits 137 and 134 words respectively. The instruction multisets agree with retail before padding. Ten and sixteen guards reorder independent burst setup instructions. One additional guard keeps the final alignment NOP within the second symbol's 540-byte extent. The ledger now contains 93,557 rows covering 1,734 functions.

For each routine, 96 cases compared both complete request buffers and helper arguments under retail, raw and padded MIPS. The first hook changed the source point before the second read. Native SDK32 tests checked 131,072 cases at each of -O0 and -O2, covering all selector and channel pairs in each preset. Both builds caught mutations of the trail count, burst value and selector. The real effect handlers were outside these tests.

The frozen 541-slot inventory has 293 assembly entries covering 243,596 bytes with 158 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The two changed sources forced both affected objects to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,758 converted functions matched with zero address drift. Of these, 4,024 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
