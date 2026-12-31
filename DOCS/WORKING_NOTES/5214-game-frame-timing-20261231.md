# Frame timing and history index scheduling - 2026-12-31

[updateFrameTiming](../../conker/src/game_45B80.c#L615)
(func_15019F20) now computes the divided time before the accumulated
tick count and clears the step before saving the remainder on the
short path. IDO shares the history index byte load with the array
store. The increment still uses the cached index, including when
the history store overlaps the index byte.

Compared with [Note 4865](4865-game-frame-timing-20261229.md), the
count fell from 137 guards to 133. Of those, 132 change words and
one only changes relocation records. The 191-word body, 24-byte
frame, single alignment word and 15 neighbors are unchanged in size.
A 122-guard trial was rejected because it loaded D_800BE619 before
the writes to D_800BE9AC and D_800BE9B0.

Run `python3 -B scripts/verify-frame-timing.py` in WSL with the built
US image. All 3,430 fixtures at both stack phases retained the timing
memory access order, final state and callback observations. The
53-word caller check passed. Native -O0 and -O2 runs passed 3,430
cases each under UBSan. All ten deliberate errors were detected.
The history page and uncached increment controls support the current
and archived source forms. The archived mutations remain identical.

All 1,475 production object hashes, ELF, map, binary and progress CSV
were unchanged. The 67,108,864-byte US ROM matches SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
