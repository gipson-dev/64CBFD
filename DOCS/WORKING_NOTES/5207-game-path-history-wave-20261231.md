# Path history clipping and wave scheduling - 2026-12-31

[clipPathHistoryAndUpdateWave](../../conker/src/game/generated_1FA770.c#L437)
(func_151CF120) clips the oldest path segment to the length limit and
updates sine offsets along the retained records. The IDO-only label
separates endpoint interpolation from the segment length update.
The original arithmetic and traversal order are unchanged.

Compared with [Note 2987](2987-game-path-history-clipping-wave-callback-guarded-match-20261211.md),
direct words increased from 85 to 93 of 152. All 59 remaining guards
modify words. The frame stays at 96 bytes with nine relocations and no
padding. The other 48 primary object functions and data were unchanged.

The raw MIPS routine agreed with retail on the public state, helper calls,
and preserved registers for 1,104 cases covering every instruction.
The native dispatcher passed the same vectors at -O0, -O2 and -O3.
The local replay in conker/build/asm-5208-private/verify.py uses the
existing path history model and native harness with the current source
and linked symbols. It depends on the private study baseline.

The rebuilt owner and all 1,475 production objects matched their saved
hashes. The ELF, map, linked image and progress CSV were unchanged.
All 5,919 converted functions match with zero address drift. The full
US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
