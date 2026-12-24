# Interior entry paths in retained assembly - 2026-12-24

Run `python -B scripts/verify-assembly-inventory.py --registers --interiors` and `python -B scripts/test_assembly_boundaries.py`. The report checks the complete linked Init, Game and Debugger text against the extracted US image before printing interior paths. All nine synthetic tests passed. The primary entry report from [Note 3986](3986-assembly-boundaries-20261224.md) was unchanged.

## Scope and results

The scanner found 111 external direct transfer sites targeting 41 distinct interior addresses in 18 of the 136 assembly slots. Starting at each target, it follows local direct branches, assumes calls can return and stops at register jumps or traps. It subtracts exits already visible from the primary entry. Of the 41 targets, 33 exposed additional exits. After deduplication there were 31 direct departures, two register jumps and ten return sites. These are static paths. Embedded data may decode as instructions, and computed destinations and execution frequency remain unknown.

- The two additional register jumps use t0 at 150AB984 and 150AC2A4. Keep the coupled paths in 150AB1F0 and 150AC1C4 together for caller review. An entry-only trace misses both jumps.
- The two paths starting at 150ABEEC and 150AC0F8 can fall through from 150AC1C0 into 150AC1C4. Preserve that boundary when examining the t0 transfers.
- The six Init calls to 100078B4 reach the jump at 100079D0 to 10007A38. Keep that shared diagnostic exit.

## Cross-section callers

All 27 Game JAL sites agreed with [the Note 3735 table](3735-game-interior-calls.tsv). Seven more JAL sites in Init target the vector helpers. Their destinations and offsets agree with the R_MIPS_26 relocations in build/src/init_A420.c.o relative to 1000A420.

| Entry | Init owner | Init JAL addresses | Game sites | Return |
| --- | --- | --- | ---: | --- |
| 150AD900 | func_1000A750 | 1000AD58, 1000ADD0, 1000AED8 | 7 | 150AD928 |
| 150AD930 | func_1000A750 | 1000AD90, 1000AEE4 | 6 | 150AD954 |
| 150AD960 | func_1000A420 | 1000A464, 1000A4FC | 6 | 150AD990 |

The two dot-product expressions in init_A420.c correspond to three linked call sites. Include all three when checking the DADB0 object. Keep the progress extent at 150AD8B0 separate from the callable entry list. No conversion or matching credit changed. No production source, ROM, guard or host-port changes.
