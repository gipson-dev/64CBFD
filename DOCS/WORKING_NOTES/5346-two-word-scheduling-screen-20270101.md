# Two-word scheduling screen

At `3834c1223`, four high-ranked candidates each had two guarded words.
The following IDO 5.3 trials used the owner compile options and tested
renamed copies in batches of 32. Counts include equivalent spellings.
No batch candidate scored below two differences, so none advanced to
single-function replacement, runtime validation or production linking.

| Function | Trials | Source changes tested | Remaining retail requirement |
| --- | ---: | --- | --- |
| `func_1502378C` | 2,048 | Flag and limit widths, initialization order, signedness of index and folded loop boundaries | Set s4 to 1 before setting s2 to 25 at +0x4C |
| `func_15007168` | 1,024 | Pointer expressions, separate assignments, initialization order, comparison direction and cursor increment | Load the high half for D_800BE2F0 before D_800BE358 |
| `func_1518F1A0` | 1,024 | Cached or volatile split inputs, load order, blend expression and block boundaries | Load the target before the current value at +0xA8 |
| `func_1000E934` | 2,880 | All 720 permutations of the six independent pointer increments, each with four block layouts | Compare the channel against 3 at +0xBC and advance a1 at +0xE0 |

The save-default raw object names the jump table at +0x88 and +0x90
as `.rodata`, while the fitted object names `jtbl_80095A00_game`.
The screen used raw relocation names at those two offsets only. The
two opening HI16 bindings remained part of the comparison. Any future
positive result still needs independent table and relocation validation.

For the next Init pass, test the lifetime of the channel comparison
across the four state clears. Keep the stop call before clearing and
retain the slot order from [Note 5102](5102-init-channel-slot-order-20261230.md).
For Game, inspect the next ranked pair in `func_151389A8` before repeating
these declaration and expression permutations.
