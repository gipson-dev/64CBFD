# Channel cursor and Game register lifetimes

At 96cf37990 the controls rebuilt twice from the Make compiler commands.
For init_B1B0 the assembly processor ran before the compiler. Each screen
compiled batches of up to 160 renamed bodies after the original source
prefix. Each position counted once if its instruction or bindings differed
from the control with the current ledger applied. A different symbol size
disqualified a candidate. Counts include a control in each row and overlap
between rows. Diagnostic variants can change behavior and are unsuitable
for adoption without separate review.

| Function and variation | Texts | Retail size | Best differences | Tied control |
| --- | ---: | ---: | ---: | ---: |
| func_1000E934 saved state80 cursor across player stop | 352 | 163 | 2 | 56 |
| func_15162B28 previous stage and tag storage | 577 | 177 | 2 | 17 |
| func_15162B28 direct owner access and prior stage load | 865 | 217 | 2 | 49 |
| func_15162B28 stage switch and dispatch exits | 577 | 289 | 2 | 25 |
| func_15160B74 callback table pointer lifetime | 613 | 307 | 3 | 1 |
| func_150E68B0 zero predicate and branch boundaries | 769 | 65 | 2 | 49 |
| func_150E68B0 integral zero locals | 577 | 1 | 2 | 1 |

## Follow-up

- Saving the original state80 cursor before func_10008F24 and writing
  through it after the call did not recover the retail channel comparison
  order. Keep the comparison at +0xBC and increment at +0xE0 as the targets.
- In func_15162B28 the retail v1 holds the previous stage until +0x300
  and later holds the callback tag. Merging their C locals did not recover
  that register reuse. Moving the joint table pointer before its sentinel
  test also failed to hoist just the HI16.
- For func_150E68B0, all 576 integral local variants changed the extent.
  A separate test placing a floating zero local after the descriptor kept
  the extent in 552 of 864 modified texts but differed in at least ten
  positions. Preserve the two integer literals for the next experiment.

No candidate improved on its control. Production inputs and progress
numbers are unchanged. No full link, ROM rebuild or gameplay test ran.
