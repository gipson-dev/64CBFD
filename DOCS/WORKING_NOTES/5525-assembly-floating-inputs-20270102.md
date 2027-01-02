# Assembly conversion review and floating-point inputs

Reviewed all 132 assembly slots at f5d35f8b1 against the US ELF and retail bytes. The [per-entry report](5525-assembly-floating-inputs-20270102.tsv) preserves each prior decision alongside the new register evidence. Keep the 36 required and 96 other retained entries. This review cleared no additional conversions.

| Section | Slots | Bytes | Reads f12 through f15 | Reads other caller-saved FPRs | Either |
| --- | ---: | ---: | ---: | ---: | ---: |
| Init | 47 | 12,252 | 1 | 4 | 5 |
| Game | 84 | 57,160 | 8 | 18 | 23 |
| Debugger | 1 | 160 | 0 | 0 | 0 |
| Total | 132 | 69,572 | 9 | 22 | 28 |

The same slots flag in each category under both mode assumptions. Three Game entries appear in both read columns. The argument column includes possible o32 argument lanes. For example, sqrtf consumes f12. A read alone does not establish a custom calling convention. Register saves also count as reads.

## Findings

- The coupled Init decoder uses f19 as state across entry boundaries. At 10006998 the builder func_1000696C copies f19 to s3. At 10006DB8 it copies s3 back to f19. Instructions at 1000633C and 100070C4 clear f19. Together with the five decoder calls checked by the integer audit, this warrants reviewing the group together before attempting an ordinary C signature. The scan does not prove which definition reaches every call.
- Among the 30 slots marked `inspect` by the older entry screen, the decoder builder is the only one flagged for volatile FPR reads outside the argument lanes. The other 29 still have separate retention reasons in the report.
- Three paths stop under FR=0 at odd doubleword operands. They are the f1 save at 10005EE8, the transfer to f1 at 150A5670 and the double comparison using f7 at 150A5848. The FR=1 scan decodes all three. This is static evidence and does not establish the runtime mode.
- The earlier entry, stack and integer reports in Notes 5349, 5434 and 5493 reproduced exactly after newline normalization. The full inventory rechecked the 541 original extents, linked symbols, register decisions, direct callers, shared targets and interior paths. No previously converted slot reverted to assembly relative to those reports.

## Reproduction and limits

Run these commands from the repository root with a current US build.

```sh
python3 -B scripts/verify-assembly-inventory.py --retention --decisions --registers --callers --boundaries --interiors
python3 -B scripts/audit-assembly-fprs.py
python3 -B -m unittest discover -s scripts -p 'test_assembly*.py'
```

The FPR scan follows direct paths from each reviewed entry, including branch delay slots and likely annulment. It tracks possible reads of f0 through f19 before a local definition. The paired model counts both lanes of a doubleword. The independent model tracks whole registers, not individual upper bits. Calls end volatile tracking after their delay slot. Unknown instructions stop that path. The analysis does not follow indirect destinations, reconstruct callee-saved inputs, track FCSR dependencies or infer that unflagged entries are safe to convert. No code, guard, match count or ROM content changed.
