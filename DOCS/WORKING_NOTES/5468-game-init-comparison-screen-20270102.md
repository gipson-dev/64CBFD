# Game and Init comparison trials - 2027-01-02

At 185342f27 the [screen](5468-game-init-comparison-screen-20270102.csv)
covered 375 func_ entries with compiler commands and at most 48 guard rows.
For 302 functions, applying the ledger to the control reproduced the installed
function including relocations. The other 73 received no score. Of the 302,
85 had a different raw length from retail, so no word reduction is claimed
for those controls.

The 9,540 alternatives included integer types, literal suffixes, condition
order and branch boundaries. Each batch used at most 48 alternatives after
a seed-99 shuffle. Differences count instruction words including relocation
changes. No alternative matched outright.

## Full source file checks

Recompiling each of the five equal-length improvements separately confirmed
the scores. Other functions in those files retained their compiled bodies.

| Function | Differences before and after | New mismatch positions | Edit |
| --- | ---: | ---: | --- |
| func_1507E2B0 | 18 to 14 | 0 | Compare actor[0x6C] against 1U |
| func_15081E78 | 112 to 108 | 0 | Compare hit->kind against 1U |
| func_1519203C | 31 to 27 | 27 | Narrow draw to s8 |
| func_15043384 | 37 to 36 | 0 | Narrow shadowOrResource to u8 |
| func_15112520 | 107 to 104 | 3 | Add a branch boundary |

Start with func_1507E2B0. Its ten ledger rows include insertion and omission,
so four fewer differing words do not imply four fewer guards. A further
439 variants combining literal types and a shared state constant reached
13 differences in the batch only. Check constant placement before the
timer comparison and register reuse across the early return. Neither
narrowing trial establishes a safe value range.

No source or ledger changes were adopted. No new ROM verification is
claimed for these private trials.
