# Early continue in guarded loops

At cc589c4d8, 4 of 120 sites in 87 functions improved by word edit distance.
58 were unchanged and 58 worsened. No trial matched directly. The
[site report](5360-loop-continue-screen-20270101.csv) records each trial separately.

| Function | Site | Word edits before | After | Raw words before / after / fitted |
| --- | ---: | ---: | ---: | --- |
| func_150A0D8C | 37 | 25 | 15 | 173 / 173 / 173 |
| func_1508BF14 | 82 | 108 | 106 | 160 / 160 / 160 |
| func_150891E8 | 96 | 175 | 172 | 335 / 335 / 321 |
| func_15086364 | 110 | 312 | 296 | 535 / 535 / 539 |

Start with the actor scan at site 37. Its fixed-offset differences fell from
27 to 17 without changing size. Check register lifetimes around the nested
actor test before considering any ledger changes. All five Init sites held
steady or worsened.

## Method and limits

For each selected braced for loop, replace the final braced conditional
with an early continue on the negated condition and unindent its body.
Compile one site at a time in a private copy using the unit's IDO command
from the forced Make dry run. Use the first compile pass for that source,
retrying the last pass when the control fails to reproduce an expected
ledger word. Ten sites needed the last pass. Every selected control
reproduced every expected instruction at its recorded raw offset.

Compare the raw function with the fitted production object in four-byte
words. Fixed-offset counts include trailing words. Edit distance charges
one per insertion, deletion or substitution. Site 24 illustrates the risk
of relying on offsets alone. Differences fell from 276 to 85 while edits
rose from 13 to 33.

This textual screen samples loops with matching formatting. It does not
verify relocation equivalence, behavior or full production builds. No
candidate entered production and no progress count changed.
