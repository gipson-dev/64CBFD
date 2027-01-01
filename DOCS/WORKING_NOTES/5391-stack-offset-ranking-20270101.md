# Stack offset ranking

From conker, run `python3 -B ../tools/rank_guards.py --stack > build/stack-report.csv`.
Run `python3 -B -m unittest tools.tests.test_rank_guards` from the project root.

At e57494e38 the report covers 670 changed offsets in 124 fixed-size functions.
The first 12 account for 110 edits, all SP-relative. A function can use
different registers for a store and a reload, as func_151C5280 does with
$f0 and $f8. Check the entire lifetime and frame before inferring a pair.
The report excludes frame adjustments, structural edits, unknown or active
relocations, and simultaneous changes to opcode or register fields.
Offsets are signed hexadecimal bytes and delta is retail minus raw in decimal.

| Function | Edits | Raw to retail stack offsets |
| --- | ---: | --- |
| func_150C29F0 | 2 | 0x84 to 0x20 |
| func_151B9690 | 2 | 0x38 to 0x24 |
| func_151C5280 | 2 | 0xb0 to 0x88 |
| func_150380C0 | 2 | 0x48 to 0x50 |
| func_10008CE8 | 3 | 0x28 to 0x34 |
| func_1514470C | 4 | 0x2c to 0x28, 0x30 to 0x2c |
| func_1501B22C | 4 | 0x20 to 0x24, 0x30 to 0x34 |
| func_150311C4 | 5 | 0x88 to 0x50 |
| func_1518A094 | 6 | 0x38 to 0x3c |
| func_15095D34 | 6 | 0x4 to 0xc, 0x0 to 0x8, 0x2 to 0xa |
| func_1517FB9C | 11 | 0x44 to 0x4c, 0x4 to 0x8, 0x40 to 0x44, 0x8 to 0x40, 0x0 to 0x4 |
| func_150EFEC8 | 63 | 60 distinct moves |

The Make-derived owner commands reproduced every changed offset for these
12 controls. Across 16 alternative profiles per owner, 116 trials retained
the original difference count and 76 increased it. None reduced it.
The private compiler commands and observations are in
`conker/build/asm-5397-private/stack43.py` and `stack43.json`.

For mixed groups, inspect func_15010A60 and func_15112A80 next. They have
one and two other edits respectively. Nine ranking tests passed. The default,
family and shift reports were byte-identical before and after this change.
No C, guard, build or matching-credit changes.
