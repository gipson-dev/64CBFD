# Compiler replay for routines with inserted or omitted words

At 05b5ab0c3, the [owner profiles](5420-length-edit-profiles-20270101.csv)
cover the remaining 274 guarded functions. Together with the 474 fixed-size
groups in [Note 5418](5418-large-ido-profiles-20270101.md), this covers all
748 guarded functions. Run under WSL from the checkout with the build dependencies.

```sh
python3 -B scripts/test-screen-ido-passes.py
python3 -B scripts/screen-ido-passes.py --length-edits -j 7 > /tmp/length-edits.csv
```

Each cell shows edit distance followed by the signed difference in word count
(raw minus target). A word includes its relocation list. Blank relocation
fields inherit the control references while an explicit dash clears them.
The target is the raw control with the ledger applied before padding and
symbol remapping. Fixed-size groups still use positional differences.

The repeat run reproduced every score across 17,214 alternatives. Of 68
routines with a lower distance, 14 had an improvement at the target length.
None reached zero. Excluding CPU overrides left 23 trials across 12 routines.
Direct driver compilation reproduced the length and distance of all 23.
Only five routines had fewer positional differences than existing guard rows.

| Function | Pass | Current rows | Positional differences |
| --- | --- | ---: | ---: |
| func_15114A1C | -no_r23 | 92 | 34 |
| func_15102D90 | -noxbb | 64 | 47 |
| func_1507AA48 | -no_at_compression | 62 | 49 |
| func_151AE0E4 | -noxbb | 49 | 48 |
| func_1508DC24 | -no_r23 | 680 | 616 |

Start with the [resource cache sweep](2658-game-resource-cache-sweep-guarded-byte-match-20261123.md).
Check saved registers, the release callback and post-call table reloads before
changing the ledger. For comparison, func_151C7038 scored 16 at the right
length but differed at 23 positions against 21 current rows. The lowest
distance of 7 for func_1502EAFC was still two words short.

These are screening results only. No production object, guard, or matching
credit changed.
