# Vertex texture scrolling matches without guards - 2026-12-24

Placing the [viewport renderer](3061-game-viewport-renderer-frame-match-20261215.md) after the [vertex scroll update](3033-game-vertex-texture-scroll-match-20261214.md) restores the scale constant 0x38C90FDB to offset zero. The existing D_800A2CC0 mapping resolves the load at +0x64 directly. The 151 instructions, 104-byte frame and three alignment words match retail.

The viewport table now starts at +4 in the compiler pool. Its existing guard at +0x170 checks that input offset and still binds the load to jtbl_800A2C2C. Comparing all 14 functions by symbol found only the two changed load offsets and identical relative relocations. The 35 switch destinations matched both the prior compiler output and linked Game data. The padded object was byte-identical.

## Verification

Run `python3 -B scripts/verify-vertex-scroll.py` with the local US image, ELF, Note 3033 baseline and 32-bit toolchain. The script reuses the original behavioral fixtures with fresh compiler output and the current frame caller.

- Retail, compiled and linked instructions agreed on 660 cases per stream, including 330 through func_151749F8. All three agreed at 644 interrupted memory accesses. The oracle reached 145 instructions. Six unsigned halfword sign corrections remain unreachable.
- Native checks ran 554 defined cases each at O0, O2 and O3, including 277 through the C caller. All 18 negative control runs detected their changes. Trigonometry was modeled. The 24 cases involving unwritten offsets remain guest-only. No gameplay or hardware test was run.
- Make rebuilt generated_138520.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,206 word guards across 1,689 functions and 4,226 guard-free functions (71.45% of 5,915).
