# Locating IDO store and multiply ordering changes

Run `python3 -B scripts/verify-ido-store-order.py` under WSL from the
repository root. The [check](../../scripts/verify-ido-store-order.py)
captures the binary inputs to uopt, ugen and as1 using a disposable copy
of IDO 5.3. It reads the Make commands, checks the copied compiler against
the ordinary compiler on the original source and compares word and
relocation pairs for each trial. It does not edit compiler intermediates.

## Scale matrix

In func_150A7CB0, swapping the last two C assignments changes all three
stage inputs. The binary records entering as1 contain the stores to
offsets 60 then 56 in the swapped case. This is the desired order.
The final object nevertheless has sw zero,56(a0), jr ra, swc1 f4,60(a0)
at words 16 through 18 in both cases. This isolates the reorder to as1
for the swapped source. The failed listing attempt in Note 5480 is no
longer needed. Any new trial must preserve the early constant setup
and check the final object after assembly.

A separate screen tried 928 combinations of placement and volatile
accesses per profile across the default and 15 assembler options.
The best score stayed at two differences. An additional 912 loop
variants missed at least seven positions. These are exploratory counts
including equivalent spellings, not eligible source changes.

## HUD sprite extents

In func_15090630 all four placements of the size operand gave byte-identical
inputs to ugen and as1. The X-only swap changed the uopt input during
verification. Do not assume identical front-end results. The multiply
differences at words 89 and 98 already persist before assembly, so
assembler scheduling alone cannot distinguish these four expressions.
Future work should investigate expression representation before ugen.

The four HUD tests and the guard count check passed. Both functions
retain two guards. No production inputs changed from Note 5494.
