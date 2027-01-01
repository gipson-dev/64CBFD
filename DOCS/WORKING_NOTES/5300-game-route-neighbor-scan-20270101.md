# Game route neighbor scan scheduling

[selectPreferredRouteNeighbor](../../conker/src/game/generated_B3020.c#L1589)
reads the first neighbor before initializing the remaining scan index.
An IDO-only label separates those operations. Of 60 initializer orders
and label placements, 20 retained the 91-word slot. The chosen variant
matches 54 words directly, up from 49. It removes guards at 0x08C,
0x090, 0x098, 0x0B0, 0x0C0 and 0x158 and adds one at 0x064.

All four relocation bindings and 68 neighboring functions stayed identical.
scripts/verify-route-neighbor-preference.py compares 4,688 symbolic paths
with retail and checks seven caller sites including their delay slots.
The production recipe compiles the primary and normal profiles and
the category boundaries translation unit for the same owner.

Production evidence in conker/build/asm-5304-private compares 1,475
objects, ELF, binary, map and progress against 7300aff6a.
The US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
