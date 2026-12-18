# 3297 - Script queries

The callback in slot 0x800884A8 of D_80088498 handles queries 26–45. The table appears in retail dispatch paths at 0x1509BF90 and 0x150AE180. The aligned ROM census found the slot at 0x22CF68 and no direct JAL. The callback takes an index, query number and pointer to script words. Unknown queries return zero.

Query 34 reads the weight count from word 2. It draws once, even for an empty list. The first nonzero weight whose cumulative total reaches the truncated threshold wins. The fallback is count minus one. Query 27 requires a valid record and reads the halfword at offset 2. Query 43 checks for a null pointer before testing bit 0x2000. Query 44 passes the script view only in mode 3.

## Match evidence

All 182 instructions at ROM 0xCD2BC compile directly with a 48-byte frame. The final three zero words in the 185-word slot are alignment. The 20 targets at ROM 0x243FC0 match the compiler table rebased to the retail entry. All 43 relocation sites passed five link layouts. The Makefile binds the pool to jtbl_8009F500_game. The ledger change removes only the three argument-home omissions for the placeholder. No replacement guards were added.

The retail, raw C, padded and private Make versions each passed 550 guest cases. Only word 107 was unvisited. Native tests passed at -O0, -O2 and -O3 and detected four mutations. The tests simulate provider results and do not establish in-game script behavior.

The production ELF matches the independently predicted image. The neighboring `func_1509F850` remains a placeholder. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes were preserved. ELF SHA-256 `e11123d7b3c0dbec30c14878e82d17b802296a11c3d5c7db51d984b09849b8dc`.
