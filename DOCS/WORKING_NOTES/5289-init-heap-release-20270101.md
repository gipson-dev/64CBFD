# Init heap release scheduling

[releaseHeapBlock](../../conker/src/init_3C40.c#L209) (func_10004074) now needs 94 guards, down from 95.
An IDO-only label after the predecessor assignment changes only the base of the load at +0x14C
from v0 to v1. Both incoming paths copy v0 into v1, in the taken branch delay slot at word 76
or at word 82. The 119-word body retains its 56-byte frame, all 12 relocation bindings and six unchanged neighbors.

On little-endian hosts the original byte store cleared the low size byte. The native test
caught this at -O0. Masking off the high tag byte preserves the size on these hosts.
The N64 build keeps the original byte store.

[Heap regression test](../../scripts/verify-heap-release.py) passed 311 guest comparisons,
including 76 executions of the recovered load. Native tests covered 310 releases across
eight-block layouts and a null pointer at each of -O0, -O2 and -O3.
Both allocator suites passed. All 1,475 production objects, ELF, map, binary and progress
matched the 32b3547fd baseline. The 67,108,864-byte US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
