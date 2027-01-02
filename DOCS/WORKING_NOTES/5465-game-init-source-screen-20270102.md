# Game and Init source screen - 2027-01-02

At ea85e58c9, [the per-function results](5465-game-init-source-screen-20270102.csv)
cover 472 guarded routines with at most 80 rows and an available primary
compiler command. Of those, 302 passed the comparison checks. No trial
reproduced a complete fitted function. Production is unchanged.

| Section | Compared functions | Diagnostic variants |
| --- | ---: | ---: |
| Game | 290 | 9,885 |
| Init | 12 | 345 |
| Total | 302 | 10,230 |

The private screen used the saved Make commands from asm-5545-private
and current source prefixes. For each routine IDO compiled a renamed
control and up to 55 variants in one file. Probes inserted a label, added
a return at a branch boundary or swapped adjacent assignments. The
control with the current ledger applied had to equal the installed object.
Each word and its relocations counted as one position. Different lengths
were excluded from ranking. For 98 controls the raw length differed, so
a trial with the correct length alone does not establish an improvement.

The remaining 170 routines comprised 84 unsupported source shapes,
41 controls that differed from the fitted object, 27 batch compilation
failures, 15 probe errors and three empty sets. These are unscored.
Assignment swaps can violate dependencies. In particular, the trial for
func_15004CE0 reads the old cursor and the one for func_150FB324 uses an
uninitialized owner. Discard both.

## Full source comparisons

These seven same-length label trials reduced differences when recompiled
in their original translation units. All neighboring function bodies and
relocations were unchanged. New positions count previously matching words
or bindings that the trial disturbed. These figures measure direct output,
not the number of rows a new guard ledger would require.

| Function | Label immediately before | Control | Trial | New positions |
| --- | --- | ---: | ---: | ---: |
| func_1507E2B0 | Byte 0x6C test | 18 | 17 | 0 |
| func_150EFA4C | Success return | 29 | 28 | 0 |
| func_15112520 | Timer and delay test | 107 | 106 | 0 |
| func_150B1484 | Gravity clear | 71 | 70 | 0 |
| func_151739B0 | Element reset | 60 | 59 | 1 |
| func_15108658 | Remaining time decrement | 35 | 31 | 5 |
| func_15085430 | Old Z position store | 36 | 32 | 19 |

Prioritize the first two for further work. The paired animation timer
still needs the gate and state constants in separate registers. A second
screen of 368 variants plus a control varied type, initialization point,
constant uses and labels. None beat 17. For the attachment callback,
inspect the return join before changing the vector assignments.

Separate trail trials on func_150F81BC moved the age step into the emission
block. IDO put it at +0x98 instead of +0x94 and shifted the request and
payload. Retain the existing frame checks from [Note 4573](4573-game-trail-samples-20261227.md).
No trial received matching credit or advanced to runtime acceptance.
