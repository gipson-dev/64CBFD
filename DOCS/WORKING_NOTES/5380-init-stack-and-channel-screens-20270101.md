# Init sequence stack and channel loop screens

Baseline 86dc06111. Neither screen improved the compiled words and relocations.
The counts include repeated controls and overlapping candidates. These are
compiler experiments only. Some variants change semantics and were never
eligible for installation without separate review and behavioral checks.

| Function and search | Compiles | Retail size | Tied best at retail size |
| --- | ---: | ---: | ---: |
| Sequence local aggregates, arrays and order | 673 | 643 | 33 |
| Sequence implicit lookup and extra locals | 2,305 | 1,105 | 1 |
| Sequence table pointers and indexed locals | 1,955 | 1,569 | 7 |
| Sequence local copies and lifetime changes | 2,989 | 1,555 | 1 |
| Channel comparison, increment and block placement | 1,621 | 1,369 | 9 |
| Channel tail stores and loop exits | 4,465 | 3,073 | 1 |

The screen used the unit compiler command from Make with renamed functions
in batches of 180. It compared every word and relocation in the retail
extent and required an equal symbol size for a tie or improvement.

## Sequence buffer replacement

func_10008CE8 still differs at 0x40, 0xF4 and 0x198. The pointer lives
at sp+0x28 and needs sp+0x34. Recomputing D_8003CA3C[idx] at each use
moved the spill to sp+0x30 but displaced the sp+0x2C value to sp+0x28.
That change also broke 0xDC and 0x18C. The next search should preserve
the latter pair and the source spill at sp+0x3C. Skip padding-only
variants that change the 64-byte frame.

## Channel state reset

func_1000E934 still exchanges the channel comparison at 0xBC with the
state80 increment at 0xE0. Moving the final store, changing the exit form
and inserting more loop boundaries did not resolve it. Investigate the
lifetime of state80 across the stop call before trying more tail edits.

## Baseline checks

The unchanged sequence regression passed 192 paired cases, six native
polling cases and two negative controls. The channel regression passed
five paired MIPS cases and three native profiles with three negative
controls. Guard counts passed. All 1,475 objects, ELF, binary, map and
progress CSV retained the previous hashes. The US ROM passed at 67,108,864
bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No new clean
build or gameplay test was performed. No matching credit was added.
