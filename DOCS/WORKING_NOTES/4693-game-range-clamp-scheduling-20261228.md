# Game range clamp scheduling - 2026-12-28

[orderAndClipRange](../../conker/src/game_16EE20.c#L973) (func_15143D18) now emits all 36 instructions directly from IDO with no relocations or padding. This retires the 13 guards from [Note 1075](1075-game-range-clamp-byte-match-20261007.md).

Both the bounds and the incoming endpoints may be reversed. Retail sorts each pair with XOR swaps, then raises only the first endpoint to the lower bound and lowers only the last endpoint to the upper bound. Disjoint inputs can therefore produce a reversed result. Both [the record query](../../conker/src/game_16EE20.c#L867) and [the node walker](../../conker/src/game_1944C0.c#L1033) test first < last before iterating.

Separating the comparison snapshots from the swap and reading through the endpoint pointers for the final XOR and clipping comparisons recovered the register lifetimes. Writing the first XOR as *last ^ *first recovered retail operand order.

## Verification

- Run `PYTHONPATH=. python3 -B scripts/verify-range-clamp-scheduling.py` with Unicorn, the production build and US image. Fresh IDO output agrees with the fitted object, linked ELF and ROM. The two direct call sites are 0x15143918 and 0x151690BC.
- The 8,100 MIPS cases cover 6,561 independent inputs, 729 shared-pointer inputs and 810 calls through the linked caller windows. Both windows run through the signed comparison after the call. Tests check endpoint canaries, stack restoration and both saved registers. The full query and node walks were outside this test.
- Each SDK32 build at -O0, -O2 and -O3 passed 7,290 cases including signed limits. Each caught reversed bound ordering and an inverted upper clip.
- The other 83 raw functions retained their bytes and relocations against 67c794aed. All 770 native aliases are distinct. The unrelated IDO pointer warning at line 1557, native return warnings and duplicate Make recipes remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
