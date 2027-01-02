# Compiler selection for guard screening

At c554c2d5d, four of the 718 guarded functions had historical screening
indices that selected a different compiler invocation from the one used
by the production padder. The Make recipes already selected the intended
objects. The screen now reads explicit function-object assignments from
the expanded Make plan, including continued lines. It requires one matching
compiler output for the qualified source and rejects conflicting bindings.
The historical profile remains the fallback for implicit owners.

All 56 guarded functions with explicit bindings agreed after the change.
Nine screen tests passed, including binding precedence and failure cases.

| Function | Selected object suffix | Result |
| --- | --- | --- |
| func_1504B0FC | .input.compact | 40 differences, no allocation improvement |
| func_15080828 | .paired.compact | 25 differences, no allocation improvement |
| func_151E1744 | .paired.compact | 122 differences, no allocation improvement |
| func_15094AB8 | .paired.compact | One insertion, no reduction in 72 trials |

Reproduce from the repository root with the usual WSL dependencies.

```sh
python3 -B scripts/test-screen-ido-passes.py
python3 -B scripts/screen-ido-passes.py --allocation func_1504B0FC func_15080828 func_151E1744
python3 -B scripts/screen-ido-passes.py --rank-length-edits func_15094AB8
```

The reference image has consecutive return and delay-slot pairs at
0x15094E90 and 0x15094E98. A byte scan of conker.us.bin found no literal
0x15094E98 or direct J or JAL to it. That cannot rule out computed entry.
Keep the existing slot and guard pending independent boundary evidence.

Source screens for glyph lookup, animation dispatch, the request flag,
directional emission, settling display lists and attached point effects
did not recover direct matches. The last two were also replayed under
their paired profiles. No production source, guard or count changed.
