# Game column callback traversal - 2026-12-28

[runColumnCallbacks](../../conker/src/game_1944C0.c#L124) (func_15167010) emits all 23 words directly from IDO, including the return delay slot. Both relocations bind D_8008B4A8. This retires the 14 guards from [Note 138](138-game-callback-table-traversal-match-20260926.md), including the inserted stack restore.

The indexed loop with a local constant count of 101 recovers the 40-byte frame, saved registers s0 through s2 and the end pointer at base + 0x1484. Substituting the literal 101 in the loop condition produced 21 words and a different relocation layout.

The [caller](../../conker/src/game_45B80.c#L449) skips the scan when D_800BEAC0 is nonzero. Each 52-byte descriptor holds a callback at +0x18. This driver invokes it without an argument, as confirmed by the [registered counter update](../../conker/src/game/generated_19A8B0.c#L51). The shared struct115 declaration still uses an actor pointer for that field, so the cast stays local. The retail table binds the same routine at indices 17 and 102. Only index 17 is in range.

## Verification

- Run `PYTHONPATH=. python3 -B scripts/verify-column-callbacks.py` with Unicorn, the production build and US image. The verifier compares fresh IDO output to the fitted object, binds the two relocations and checks the linked driver, caller window, callback and 103 table records against the ROM.
- All 832 MIPS cases passed. The caller window at 0x1501941C uses the actual driver and counter update with both gate states, four step values and either the retail table or a single registration in each position. The test checks cursor order at the null test because the backedge preloads the next callback in its delay slot. It also checks saved registers, counter saturation and the exclusion of slots 101 and 102. Full gameplay was outside this test.
- SDK32 at -O0, -O2 and -O3 passed all 103 positions and caught both 100- and 102-column controls.
- The other 41 raw functions retained their bytes and relocations against b03915d89. All 771 native aliases are distinct. The unrelated IDO pointer warning at line 389, native return warnings and duplicate Make recipes remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
