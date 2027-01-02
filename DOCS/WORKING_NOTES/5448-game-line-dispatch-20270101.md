# Line callback dispatcher matches directly

Starting from ed1591500, [func_1514C470](../../conker/src/game/generated_176A00.c#L1142)
now compiles to 130 retail words with both table relocations intact.
A local pointX holds the endpoint during step calculation and the
running X coordinate during dispatch. Initializing the three coordinates
in X, Y, Z order and advancing X before the index reproduces the retail
register allocation and schedule. The callback, count check and step
formulas are unchanged.

All 21 guards were removed. The other 33 compact functions retained
their original bytes and bindings. The fitted object is byte-identical.

[The verification script](../../scripts/verify-line-dispatch.py) checks
the unpatched object, fitted object, ELF and retail image. The guest
suite ran 656 cases, covering 129 executable words. The SDK32 tests
ran 408 cases at each of O0, O2 and O3 with seven negative controls.
The current ELF supplies symbols for this replay. Historical replays
still default to the frozen ELF. Callbacks were modeled and hardware
behavior was not tested.

The private link matched the production ELF and binary. Targeted Make
preserved 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines matched. The complete US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
