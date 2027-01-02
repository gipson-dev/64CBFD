# Assembly stack review - 2027-01-01

[Per-entry evidence](5434-assembly-stack-review-20270101.tsv) covers all 69,572 bytes in 132
assembly slots at 02dd73583. Keep 36 classified as required assembly
and 96 retained for their recorded reasons. None gained conversion
clearance. Revisit retained routines if new ABI or compiler evidence emerges.

| Section | Slots | Incoming reads | Incoming writes | Below current SP |
| --- | ---: | ---: | ---: | ---: |
| Init | 47 | 6 | 5 | 0 |
| Game | 84 | 32 | 5 | 7 |
| Debugger | 1 | 0 | 0 | 0 |
| Total | 132 | 38 | 10 | 7 |

Columns overlap. Forty slots have at least one signal. Of the 30 left
for inspection by the entry screen, ten touch the incoming area and
two access memory below SP. For example, func_150A6538 saves ra at
entry SP despite allocating 32 bytes. func_150A7A48 and func_150A8050
access offsets -0x20 and -0x14 below SP. Incoming accesses can be
ordinary argument loads or spills. They alone cannot prove a custom ABI.

The other 18 split evenly between Init and Game. Init includes device
stores, a fill loop with a late count read, three coupled decoder entries,
two queue helpers, bzero and sqrtf. Game includes two shared renderer
paths, four matrix or geometry routines with register or rounding
constraints and three 64-bit generator routines. The linked decisions
in the table remain applicable even where stack analysis finds nothing.

Tracking from the primary entry gives return deltas of +0x40 for
func_150A515C and +0x60 for func_150A94DC. Incoming jumps to 150A5174
and 150A956C respectively support shared frame usage. Six slots have
paths that stop at dynamic SP changes. The scan follows direct branches
and their delay slots, assumes calls restore SP, and cannot resolve
arbitrary pointer aliases, indirect entries or infeasible paths.

## Reproduction

Run python3 -B scripts/audit-assembly-stack.py and compare stdout to
the TSV. Run scripts/test_assembly_stack.py and scripts/test_assembly_boundaries.py
with Python 3. The inventory checks passed with --retention --decisions
--boundaries --interiors --callers, including 307 Game calls in 134 caller
slots. The entry scan agreed with Note 5349. Production inputs are unchanged
from the clean reproduction in Note 5433.
