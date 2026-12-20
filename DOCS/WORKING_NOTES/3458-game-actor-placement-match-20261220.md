# Note 3458 - Actor placement and team spawn selection

## Behavior

The three direct callers are func_1507DFE4, func_1507E114 and func_15085430. The eleven-argument placement provider masks the primary selection to twelve bits, bounds it against the point count and returns 1 if the point table is absent. It can recover the saved selection from linked state at offset 0x11B. The existing actor slot sentinel is 255.

Team placement scans a 32-bit candidate mask. It skips the previous point at offset 0x1B0 and maximizes the nearest opponent's squared horizontal distance plus a squared random bonus. This path assumes a valid actor slot and a populated team mask, as in retail. Alternate points can supply the output coordinates, view, headings and state while the saved selection retains the primary index. The non-team multiplayer path applies a randomized lateral offset.

## Matching and checks

The compiler produced 406 of 424 words directly. Eighteen relocation-aware scheduling guards permute existing instructions at words 13-14, 101 and 104, and within 221-235. Both branch-likely instructions retain their original delay slots and relative offsets. The constants D_8009D960 and D_8009D964 use the existing data bindings so the adjacent jump table stays in place.

The unguarded MIPS object passed 8,192 comparisons with controlled random and trigonometric calls. A 32-bit native harness passed 4,096 cases at each of -O0 and -O2. Tools commit aaab6191 tests the linked slot, missing table, saved selection, alternate fallback and output fields. All 72 selected tests passed. Gameplay remains untested.

Predicted, isolated Make and production ELF SHA-256 agree at `d877429a68df3a528d6be9a18200099c99be31ae56bbbc91410cd4a39090332b`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. Seven symbol-table entries changed order with their addresses preserved.
