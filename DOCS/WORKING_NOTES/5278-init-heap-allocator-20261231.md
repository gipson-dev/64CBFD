# Init bidirectional heap alignment - 2026-12-31

[allocateHeapBlock](../../conker/src/init_3C40.c#L17)
(func_10003C6C) reads the mask from its local alignment table before
rounding the size to a multiple of four. The offset lookup follows.
This keeps the corrected rear allocation arithmetic from
[Note 789](789-init-bitmap-allocator-provenance-and-rear-bound-correction-20261003.md).
The count fell from 231 to 228 guards. IDO emits 257 words with a
160-byte frame. The US slot includes the final delay-slot nop for
258 words with a 112-byte frame. All six neighboring routines matched.

## Verification

- Run `python3 scripts/verify-init-heap-allocator.py` under WSL after
  building US. All 2,240 paired guest cases matched. They cover both
  directions, five alignment classes, 14 sizes, four request modes
  and four heap layouts. The checks compare return addresses, the
  heap and free-list links, diagnostics and helper calls. The harness
  models interrupt masking, heap maintenance and failure notification.
- All eight native -O2 tests passed with
  `python3 -m unittest tools.tests.test_init_bitmap_allocator_contract`,
  including mixed-direction allocation, exhaustion and heap bounds.
  No hardware test ran.
- All 1,475 production objects, ELF, map, binary and progress CSV matched
  their snapshots. All 5,919 converted functions matched without drift.
  The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
