# Note 3335 - Frame timing

The void call from `func_1501905C` updates elapsed time and its reciprocal, maintains a ten-sample history and calls `func_150A019C`. Reversing the two independent clear statements in C makes IDO store time, store the reciprocal and then reload time in retail order. Preserve the positive-zero accumulator and the unusual subtraction of quotient times total.

The unpatched candidate agreed with retail in 6,908 guest runs across two stack phases including signed zeros and subnormals. The previous build differed in public access order in 1,662 runs. Native 32-bit O0 and O2 each passed 3,430 cases. Ordinary remainder, reversed subtraction sign and uncached index controls all failed.

## Match boundaries

The 191-word compiler body uses 144 guarded entries including one relocation-only change. This is a guarded match. Register allocation, branch and delay-slot scheduling, residual address materialization and the shared history upper address account for the changes. The quotient store moves ahead of the divide check only on the path where the byte divisor exceeds one. History entries zero and one must share a signed-low upper address. The end pointer uses D_800BE610. Seven link placements passed and stale instruction and relocation controls failed.

The 192-word slot including padding matched retail. The independent prediction and both Make builds produced ELF SHA-256 `0d8a95b576f8d837c8777cc7037bf4324c60f62ea9b0480213e9622d0ab00271`. All 1,454 other objects, 5,947 unrelated functions and 189,088 protected data bytes stayed fixed. Repeat dry run planned zero compiles.

Total 5,298 / 5,526 (95.87%). Game 4,625 / 4,853 (95.30%). No address drift. The rotation experiment in Note 3334 remains private.
