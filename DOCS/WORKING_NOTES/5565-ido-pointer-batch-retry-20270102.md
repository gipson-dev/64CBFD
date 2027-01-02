# IDO pointer and loop screening at 814bc3205

The previous cast search discarded a function's entire batch when IDO
rejected one variant. This retry split batches larger than 45 into groups
of 20 and bisected failing groups down to individual variants. Each trial
changed a single pointer conversion through u32 or a pointer argument.
These are exploratory compiler probes. They do not establish native pointer
safety or equivalence.

Of 685 guarded functions, 470 compiled in the original batch size and
101 had no candidate expressions. Across the other 114 functions, 2,768
additional variants compiled and 441 failed individually. None of the
2,768 produced a full match or a reduction that left every other ledger
row intact. The comparison includes word values and relocation tuples
using edited_body and removable_offsets in scripts/screen-ido-passes.py.
As a positive control, the source and ledger from before f672c500e
reproduced the three-row direct match for func_151B7328 (variant 3).

A separate screen of 124 fixed-size Game groups with at most ten guards
tested volatile pointer loads and loop condition rewrites in 68 groups.
55 had no applicable batch within the size cap and one batch failed.
None yielded a removable row. Another 45 exit shapes for func_15086BD0
left its duplicate return unresolved. Keep the defined returns in the
three weighted channel callbacks per [Note 5489](5489-weighted-return-contract-20270102.md).

Avoid repeating this single-cast search on unchanged source. The next
screen should isolate remaining failed expressions or change declaration
lifetimes around calls. No source, guard, or matching credit changed.
