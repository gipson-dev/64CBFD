# Assembly eligibility and incoming register review

At 014344033 the [live audit](../../scripts/audit-assembly-inputs.py)
rechecked [all 132 slots](5493-assembly-inputs-20270102.tsv) against the
linked ELF and retail code. Keep the 36 required and 96 retained assembly
decisions. No new C conversion is cleared. The earlier entry and stack
reports (Notes 5349 and 5434) reproduced row for row. Entry names, sections,
sizes and classifications agree with Note 4107. The evidence wording
uses the updated decisions from Note 5434.

| Section | Slots | Bytes | Possible temporary inputs |
| --- | ---: | ---: | ---: |
| Init | 47 | 12,252 | 4 |
| Game | 84 | 57,160 | 23 |
| Debugger | 1 | 160 | 0 |
| Total | 132 | 69,572 | 27 |

The last column counts slots with a possible read of t0 through t9,
HI or LO before a definition on at least one direct path. No HI or LO
input was observed. Two of the 30 entries previously marked for
inspection triggered this screen.

## Decoder evidence

- In func_1000625C, LWL at 10006294 merges with t0. LWR at 10006298
  completes the unaligned load from a0. Together they replace the word,
  so the initial partial read does not establish an extra argument.
- In func_1000696C, the load at 100069F4 reads through t9 in a branch
  delay slot. The routine also reads t8 and t7. The audit checks all five
  Init JAL sites, including their delay slots. The extra stack addresses
  below are relative to the caller's current SP. Preserve this convention
  when examining the coupled decoder. A standalone four-argument C
  signature would miss these inputs.

| JAL | t7 | t8 offset | t9 offset in delay slot |
| --- | --- | --- | --- |
| 10006540 | zero | A38 | A3C |
| 10006794 | 8002C16F | A38 | A3C |
| 100067D8 | 8002C18E | A3A | A40 |
| 1000714C | 8002C16F | 9C8 | 9CC |
| 10007194 | 8002C18E | 9D0 | 9D4 |

## Scope and replay

Start at each primary entry or the known code span in mixed data. Merge
possible incoming values at joins, model likely-branch annulment and stop
tracking volatile inputs after a call. A conditional link also has a
possible no-call path. Indirect transfers, other entry points, floating
registers and infeasible paths limit this screen. An empty result does
not establish ABI compatibility. The previous decisions still apply.

Run the following from the repository root with a US build present.
Compare the audit output to the linked TSV. All 31 tests passed, including
a mutation of a decoder call delay slot. The Init and Debugger checks
passed 12 bitmap overlap cases, 160 caller comparisons, three ordered
device stores and 130 Debugger comparisons.

```sh
python3 -B scripts/audit-assembly-inputs.py
python3 -B scripts/test_assembly_inputs.py
python3 -B scripts/test_assembly_boundaries.py
python3 -B scripts/test_assembly_stack.py
python3 -B scripts/verify-assembly-inventory.py --retention --registers --boundaries --interiors --decisions --callers
python3 -B scripts/verify-init-debugger-accesses.py
```
