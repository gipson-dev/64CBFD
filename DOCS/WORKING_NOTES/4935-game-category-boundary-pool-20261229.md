# Game category boundary pool

[buildCategoryHeightBoundaries](../../conker/src/game/translation_units/category_boundaries.c#L12) (func_15085BE8) now emits 106 of 112 words directly, up from 100. It retains the 96-byte frame and 20 relocation sites. The remaining six guards align the index and load registers at words 87 through 92.

## Why retain six guards?

The two-guard trial reversed the private stack reads for adjacent extrema. The linked ROM matched but a raw fault probe requested the wrong address at access 50. The accepted source reads the current maximum before the next minimum. This preserves the entire observed raw memory trace.

The separate no-unroll unit uses the existing B3020 literal-object rule. IDO emits -10000, 10000 and 100000 as floats at D_8009D9C0. Native code keeps the three named globals. The verifier validates all six relocation sites and their addends before translating the references into individual symbols for the original GNU rebase tests. Nine single mutations of floats or addends were rejected.

## Verification

The category suite exercised 677 fixtures at two stack phases, 364 fault cuts, 80 returning caller pairs and 144 runs across three GNU link maps. Native -O0, -O2 and UBSan passed. Five altered source controls failed as expected. These are modeled access checks without a hardware exception claim.

The other 72 functions in B3020 retained their fitted bytes and bindings. Only that object changed among 1,475 production inputs. The isolated and production links agree. The previous ELF differs in 20 symbol and string table bytes with identical decoded symbols and attributes. The map, binary and progress CSV are unchanged. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The ledger now has 75,793 entries comprising 72,942 modifications and 2,851 checks. The 798 guarded Game functions and 50 guarded Init functions remain in the denominator. All Debugger conversions remain guard-free. Assembly retention is unchanged.
