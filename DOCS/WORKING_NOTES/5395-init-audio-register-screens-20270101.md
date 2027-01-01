# Init audio register and relocation experiments

At ecc176752 the Init owner init_B1B0.c was preprocessed and compiled
with the commands from Make. Each trial replaced one body in the compact
unit. A word counted once if its bytes or relocation bindings differed
from the fitted object. Extra and missing words counted as differences.
Counts include controls and overlap between screens.

| Routine and variation | Trials | Retail size | Tied baseline | Best differences |
| --- | ---: | ---: | ---: | ---: |
| func_1000E17C mask order, comparisons and symbol reuse | 49 | 25 | 13 | 18 |
| func_1000E17C base pointer and constant lifetimes | 108 | 108 | 72 | 18 |
| func_1000C7E8 offset, maximum and clamp expressions | 88 | 35 | 4 | 20 |
| func_1000C7E8 block boundaries and horizontal coordinate copies | 144 | 84 | 12 | 20 |

The record cleanup routine has ten changed words and eight relocation-only
guards. All 24 trials reusing the first pair of symbols across the three
passes missed the 376-byte extent. The best of those emitted 356 bytes
and differed at 91 positions. Further work should isolate address lifetimes
before removing the pass aliases.

The spatial volume callback retained the 332-byte extent in 119 trials.
The earliest difference in the current code is the transfer of the Z
coordinate to f12 instead of f14 at offset 0x04. Check FPU live ranges
across the state checks before revisiting the final clamp.

Private scripts and result sets are under conker/build/asm-5401-private
(e50 results from t50.py, e51, c50 and c51). These were compiler screens
only. No trial was adopted or credited. Production inputs were unchanged.
