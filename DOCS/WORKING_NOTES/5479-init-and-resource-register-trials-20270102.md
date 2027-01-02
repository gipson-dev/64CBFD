# Init and resource register trials

At e2e15c42b, IDO probes compared instruction words and relocation tuples
with the control after applying its existing ledger rows. The score counts
differing positions plus the absolute length difference. The probes used
copies of the source with renamed variants appended in batches. For Init
the raw source was used in place of the assembly processor intermediate.
Both Init controls reproduced the exact guarded offsets. These screening
results cannot qualify a production change.

| Function | Variation | Texts | Control score | Best score |
| --- | --- | ---: | ---: | ---: |
| func_1000E934 | Saved comparison type, condition and placement | 90 | 2 | 4 |
| func_1000B3D4 | Parent loads, casts, null checks and assignment placement | 256 | 3 | 3 |
| func_15101148 | Resource load, local type and argument conversion | 552 | 3 | 3 |
| func_15101090 | Handle load, signedness, width and argument conversion | 690 | 3 | 3 |
| func_15101148 | Conditional calls, short circuits and block placement | 208 | 3 | 3 |
| func_15101090 | Conditional calls, short circuits and block placement | 208 | 3 | 3 |

Counts include equivalent spellings and diagnostic variants that are
unsuitable for adoption. The last two groups all scored three. The paired
callbacks both need t7 at +0x10 and +0x14 and a copy to a0 at +0x20.
Combining the load and test in one expression did not solve this.

For func_15101148, -O1 produced t7 but spilled it at +0x18 and emitted
41 words instead of 40. With -O2, -Wo,-regr,0,-rege,0 recovered the load
into t7 but produced 41 words with 36 differences in the common prefix.
Using -Wo,-rege,0 alone kept 40 words but used v0 and differed in 24
positions. Avoid repeating those profiles or the conditional call screens.
Keep both callbacks on the default profile. No matching credit changed.
