# IDO register allocation and assembler replay

At 7f336b1ce the [results](5424-ido-allocation-screen-20270101.csv) cover
477 fixed-size groups and three duplicate returns. Run under WSL.

```sh
python3 -B scripts/test-screen-ido-passes.py
python3 -B scripts/screen-ido-passes.py --allocation --all-fixed
python3 -B scripts/screen-ido-passes.py --assembler-extra --all-fixed
python3 -B scripts/screen-ido-passes.py --assembler-extra func_15086BD0 func_1503EA54 func_15094AB8
```

The two modes use the same production controls, which agreed for all 477
shared functions. A blank flag means no improvement. The duplicate returns
use distance and signed length delta. The other rows count positional
word and relocation differences. Three groups have no optimizer replay.

- 11,376 allocation trials produced 27 improvements across 11 functions.
  Fresh driver compilations reproduced all 27 scores. func_151BE850 was
  one word longer at its best score. No improvement occurred among the
  166 fixed-size functions with at most 12 guards.
- 11,520 assembler trials improved five fixed-size groups. None of the
  duplicate returns reached zero. The 114 private source shapes for the
  route distance helper also left the final return missing under seven
  profiles. Unreachable statements were exploratory and were discarded.
- For guMtxIdentF, local floats with -nordstore selected f2 instead of f0.
  Disabling constant promotion used f4 but also emitted repeated loads.
  The weighted callbacks skip every write to v0 on the zero-count path.
  Preserve the defined C return instead of reading an uninitialized local.

No group reached zero. The strongest same-length reduction was func_15114A1C
with -noprecolor added to -no_r23. The 94-word body differs at 19 saved
register sites, down from 34. Next check its loop roles and release calls.
No production files or matching totals changed.
