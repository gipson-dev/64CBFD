# Repeated guard patterns and comparison trials

Run `python -B ../tools/rank_guards.py --families > build/guard-families.csv`
from conker with tools commit 933e75b5. The report groups complete ledger
patterns relative to the first offset. It preserves gaps, check-only rows,
both instruction values, relocation order and targets, omissions and insertions.
Groups with more members appear first. Each member still needs its own source,
caller, compiler and linked-image checks.

At 74c3eb73a the six groups cover 13 Game functions and 135 rows.

| Functions | Rows each | Shared issue |
| --- | ---: | --- |
| 1500B8F4, 1500BAB8, 1500BC7C | 1 | Zero-count return load in weighted vertex callbacks |
| 1503EA54, 15086BD0 | 1 | Duplicate return insertion |
| 150A7DA0, guMtxIdentF | 5 | Diagonal constant in f0 versus f4 |
| 1509BE40, 1509BFB0 | 16 | Variadic argument homes and script dispatch schedule |
| 151B6928, 151BCA90 | 16 | Vertex allocation and second triangle registers |
| 15139D74, 1513A6E0 | 28 | Matching edits across the two effect routines |

Eight ranking tests passed. The existing 762-function ranking and 158 shift
candidates were identical line for line. No guard or matching credit changed.

## Compiler findings

The full game_161520 compile confirms only +0x48 and +0xAC differ for
func_15135480. Include both typed dispatcher declarations in isolated
trials. Omitting them also changes the two call delay slots. Unsigned
subtraction fixes branch direction at the cost of changing the subsequent
temporary registers. The source and compiler profile trials found no direct
match. The same issue affects the inline owner in func_150AEDF8.

Changing node ID loads in func_1513264C and the end-list comparison in
the separate -Wo,-nordstore scanner func_15195868 retained both guards.
The 436 size-expression trials for func_151BCA90 left at least 16 edits.
Inspect the second triangle packet lifetime before changing size arithmetic
again. For the weighted callbacks, preserve defined C handling of count zero
while investigating the positive-count contract in [Note 5145](5145-game-vertex-cursor-scheduling-20261230.md).

Next compare the two variadic dispatchers under the owner profile. Check
the first three argument homes and the payload cursor before trying changes
to the script call. The shared pattern does not prove matching call contracts.
