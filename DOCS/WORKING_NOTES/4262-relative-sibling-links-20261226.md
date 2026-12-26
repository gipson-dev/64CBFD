# Relative sibling links

## Game

`func_15002560` (`repairRelativeSiblingLinks`) emits all 39 words directly from C. [Note 097](097-game-relative-offset-tree-walk-match-20260926.md) documented two operand swaps at +0x48 and +0x60. Copying each base pointer and then advancing it by the signed halfword offset produces both original additions without guards. The 40-byte frame and recursive call relocation are unchanged.

The caller passes a null fallback. Each recursive call gives the child its next sibling as the fallback. The final child instead inherits the current call's fallback, even if the current node already has a sibling. The walker preserves existing links.

## Verification

- `scripts/verify-relative-sibling-links.py` checks the compact IDO bytes and relocation against the padded object, resolves the recursive call and compares the result to the production and original images.
- 384 generated trees passed in MIPS emulation and at each of -O0, -O2 and -O3 in native SDK32 builds with undefined behavior checks. Cases include empty trees, narrow and wide trees, negative offsets, and existing root links with a separate fallback. The tests compare all 512 bytes per case and check guest stack and saved registers. Malformed cycles are outside this test.
- All 26 neighboring compact functions including the caller retained their instructions and relative relocations. Production Make preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C slots match without drift. Assembly inventory remains 132. The complete 67,108,864-byte US ROM reproduced SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,289 guarded functions use 92,726 rows.
