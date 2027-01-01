# Init register allocation and split-condition trials

Baseline 485c3d05d. No source or guard changes qualified.

## Init

- For func_1000E934, 451 batched bodies included the unchanged control,
  moving the state80 cursor advance across the other pointer updates and
  clears, varying block boundaries, and testing a saved comparison with
  both separate and combined channel increments. The closest result still
  exchanges +0xBC and +0xE0. Saving the comparison early can produce a
  general register instead of the required assembler temporary. The screen
  included diagnostic permutations that move the advance past the indexed
  store. Those change the destination and are ineligible for adoption.
- For func_10001420, 64 distinct texts per profile varied pointer formation,
  register qualifiers, comparison direction and cursor increments. The
  owner profile and each IDO -Wo,-rege,N setting from 0 through 7 retained
  at least six differing words in the nine-word window. Appending -O1
  to the owner command left nine. Keep the void signature and the current
  exclusive end at base + 0xFE0.

## Game

[Split-condition results](5362-init-and-split-condition-screen-20270101.csv)
use the site identifiers from [Note 5360](5360-loop-continue-screen-20270101.md).
Each top-level conjunction was split into consecutive early exits in
short-circuit order. Sites with a top-level disjunction and the already
adopted site 37 were excluded. Fresh controls reproduced all expected
ledger words and the previous raw offset and edit counts at all 22 sites.

Across 21 functions, 11 sites tied the original edit distance, ten
worsened and only site 96 improved. For func_150891E8 the edit distance
fell from 175 to 172 with either early-exit form. Its 335 raw words still
have to fit a 321-word slot. Investigate the route projection
and the 14 omitted words before more condition splitting.

| Other batched tests | Source variations | Best remaining differences |
| --- | --- | ---: |
| func_150A7CB0 | Store order, volatile lvalues, statement grouping and matrix element types | 2 |
| func_151904BC | Callback address, key and resource evaluation boundaries | 3 |
| func_151389A8 | Explicit byte mask, timer zero and emitter call boundaries | 2 |
| func_1514654C | Integer and typed matrix bank addressing | 1 |
| func_1500707C | Ignored status handling and block arithmetic | 2 |

These are private compiler screens. The batch scores compare instruction
words over the fitted body window and do not prove binding or behavioral
equivalence. No experimental variant entered the ROM build.
