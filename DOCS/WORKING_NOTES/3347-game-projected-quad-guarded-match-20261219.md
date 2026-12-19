# Note 3347 - Projected quad vertices

The two retail callers, `func_15171F04` and `func_15172B20`, call `func_151725FC` at offsets +0x94 and +0x110. Both callers already match. The routine queries triangle slopes, constructs perpendicular axes in that plane and writes opposing vertex pairs. The local offsets truncate to signed halfwords before world translation. Texture coordinates rotate around the center selected by image size.

## Match

The 28-byte placeholder is replaced by a 329-word routine with a 168-byte frame. IDO emits 267 words directly. The other 62 expected-word guards reschedule the axis calculations, including branch displacements, register assignments, commutative operands, spills and a recomputed square. Five relocation sites move. All 17 bindings passed seven link placements. Stale word and binding controls were rejected at +0xD8. No words were inserted or omitted.

## Verification

Symbolic comparison covered all 32 combinations of five branch decisions in the changed region. It compared branch inputs, distinct arithmetic expressions, constant reads and live outputs, treating addition and multiplication as commutative. Five arithmetic mutations failed. This check does not establish floating-point exception timing or NaN payload behavior.

The unguarded and reordered MIPS code agreed with retail on return values and complete vertex buffers in 2,048 cases including 316 failures. The guest ran the original slope, cosine and sine helpers. Native 32-bit GCC at O0 and O2 replayed the recorded helper outputs and detected four mutations. No live PC rendering test was performed.

The isolated Make build, independent prediction and production ELF agree on SHA-256 `a02f7ba0267a035d1a5e1fb0670ff0d8f6f20057eb7fe32f8d34096ed1d1ce82`. The prediction covers the slot, symbol size and 15 reordered symbol and string entries. All 5,947 unrelated functions and 189,088 protected bytes stayed fixed.

Total 5,309 / 5,526 (96.07%). Game 4,636 / 4,853 (95.53%).
