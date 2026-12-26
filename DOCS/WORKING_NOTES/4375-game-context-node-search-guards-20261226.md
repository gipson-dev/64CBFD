# Context node search guard reduction

[Note 1637](1637-context-node-search-guarded-c-match-20261020.md) recorded the original 41 guards for func_151CE634. Its native alias is findType11NodeByContext. Search column 77 in both rows, then column 34 in both rows. Only a type-11 node permits the payload read at offset 0x98. The first payload with a matching context at offset 0x48 wins.

Indexing two 104-cell rows and giving the payload its own local recovers the register assignments and reduces raw output from 41 to 39 words. The end address is now D_800DCE50 plus 0x340 bytes. This function does not touch the depth counter at that address. The six compiler relocation sites pass through unchanged.

Four guards remain. IDO increments the row pointer before testing for an empty head. Retail increments it in the taken branch's delay slot on an empty list, or after exhausting a nonempty list. Two replacements, one omitted delay NOP and one insertion reproduce the retail schedule while keeping the slot at 39 words. This remains a guarded C match.

Run `python3 -B scripts/verify-game-context-node-search.py` under WSL. Raw and fitted code passed 782 guest cases with exact ordered reads, 38 reachable words each, and 42 caller windows at func_151CE51C. The positive caller path stops at the next helper. Native 32-bit UBSan tests passed 389 cases per profile at -O0, -O2 and -O3. Six negative controls failed at -O2 as expected. No gameplay or hardware testing was performed.

All 49 neighboring compiler functions retained their code and relocations. An independent full link reproduced the baseline ELF. The production object matched its independently padded counterpart and the other 1,474 objects kept their hashes. The ELF, map, binary and progress CSV were unchanged. Unrelated IDO pointer/integer warnings remain elsewhere in the unit. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,824 guard rows remain across 1,170 functions, including 1,112 Game, 57 Init and one Debugger function.
