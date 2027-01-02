# 5427 - Equal-length IDO candidates

Baseline 90c6467e9. Run in the configured WSL environment with
`python3 -B scripts/screen-ido-passes.py -j 7 --rank-length-edits`.
Run `python -B scripts/test-screen-ido-passes.py` for the five unit tests.

Two scans agreed on all shared fields in the [299 rows](5427-ido-length-ranking-20270101.csv).
Count trials once per function. The 271 functions with length edits produced
19,401 trials per scan. Across 24 functions, 52 distinct equal-length outputs
had fewer positional differences than ledger rows and reproduced through the
IDO driver. Blank sites mean no qualifying output. No output matched fully.

Compare sites including relocations against modifying guards only. For example,
func_151A0C0C has 137 rows but only 31 modifying guards. Its 42 sites would
increase the count by 11. Five functions offer potential reductions.

| Function | Modifying guards | Best sites | Driver option |
| --- | ---: | ---: | --- |
| func_150B8F44 | 368 | 277 | `-Wab,-noxbb` |
| func_151ACBD4 | 307 | 296 | `-Wo,-createbb` |
| func_1000480C | 112 | 108 | `-Wab,-nopeep` |
| func_1512DD50 | 69 | 66 | `-Wab,-noxbb` |
| func_151AE0E4 | 49 | 48 | `-Wab,-noxbb` |

Review func_150B8F44 against Note 2546 first. Its 192:-1 control uses edit
distance, which cannot be compared directly with 277 positional differences.
Check the 391-word body, 416-byte frame, branch targets and 55 relocation
sites before considering adoption. A smaller ledger alone earns no C credit.

Private stack probes also left func_150380C0 with eight floating register
differences after recovering the slots. Moving the position in func_150C29F0
displaced the packet. Reusing locals in func_151B9690 did not recover the
captured speed slot. No production changes. Guard-free C remains 5,171/5,919.
