# Register substitutions in guarded routines

At fd3c47b83, the [screen](5406-register-substitutions-20270101.csv)
separates three branch operand swaps from 13 single substitutions
and eight two-substitution patterns. Numbers are MIPS register indices.
For example, 17->18 means s1 in the raw compiler output and s2 in retail.

Group all US ledger rows by function. Reject a group on any insertion,
omission, identical word, changed relocation list or changed opcode.
Compare bits 25..21 and 20..16, plus 15..11 for opcode zero. Require
all remaining bits to match. Keep groups with at most two distinct
ordered pairs of unequal fields. For this snapshot the three groups
made up entirely of equality branches swap both operands. This filter
does not establish live ranges or prove that renaming registers is safe.

## IDO trials

| Function | Trials | Best remaining differences | Changes tested |
| --- | ---: | ---: | --- |
| func_15075650 | 432 | 2 | Actor reloads around the selection store |
| func_15162B28 | 432 | 2 | Previous stage load, types and initialization order |
| func_150E42F8 | 768 | 4 | Coordinate declarations, labels and height lifetime |
| func_150E42F8 | 256 | 4 | Z assignment inside the height query and split conditions |

Each batch included an unchanged control. Counts exclude the controls
and include equivalent spellings. Scores compare instruction words and
relocations. Diagnostic variants may change memory access or evaluation
order. None qualified for production or received matching credit.

The previous-stage load at +0x10 and comparison at +0x300 share one
byte value. The terrain routine instead exchanges two saved registers
across calls. For the next single-substitution pass, inspect the attachment
pointer at +0x110 in func_15199A10 and its last use at +0x130.
