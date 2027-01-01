# Game guard classification

From conker, run `python3 -B ../tools/rank_guards.py > build/guard-ranking.csv`.
Run `python3 -B -m unittest tools.tests.test_rank_guards` from the repository root.
The [ranking script](../../tools/rank_guards.py) now distinguishes six
previously mixed groups. All 778 functions, 67,483 guard rows, edit counts,
spans, owners and lengths agree with the previous report.

| Pattern | Functions | Next check |
| --- | --- | --- |
| FP operand swap | func_150E68B0, func_1518EF54 | Check operand order and FP behavior including NaNs. |
| Stack spill pair | func_150380C0, func_150C29F0, func_151B9690 | Check live ranges and overlapping homes throughout the frame. |
| Base displacement pair | func_15007558 | Verify the LO16 binding, pointer lifetime and signed store displacement. |

The report examines changed sites only. A pair alone cannot establish safety.
The [tests](../../tools/tests/test_rank_guards.py) include wrong base registers,
changed relocation symbols, noncommutative FP instructions and length edits.

## Compiler screen

The register and integer-width pass compiled 4,435 variants across 325 Game
functions without a complete direct match. Narrowing the command in
func_151CE51C loses the high bits of 0x60019. Reject that candidate.
Make already selects the paired renderer object for func_1517A3A0 and
the scan object for func_15195868. Compare future trials against those
objects before reporting an improvement.

No production C or guards changed. All 1,475 production object hashes,
ELF, binary, map and progress CSV matched the previous checkpoint.
The US ROM check passed for 67,108,864 bytes with SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
