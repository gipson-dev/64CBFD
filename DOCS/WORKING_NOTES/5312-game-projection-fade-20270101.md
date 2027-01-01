# Projection fade and matrix allocation scheduling

In [queueActorProjection](../../conker/src/game/generated_61D10.c#L488)
(`func_15035808`), IDO-only labels mark the distance fade calculation and
the cache-miss allocation. The arithmetic and allocation conditions are
unchanged. Direct matches rose from 60 to 66 of 345 words. Words 111,
112, 113, 116, 259 and 260 no longer require guards. Fourteen existing
expected words changed. No guard was added. The raw object retained its
216-byte frame, 34 relocation sites and all nine neighboring functions.

The [guest fixture](../../tools/tests/game_projection_submit_15035808_guest.py)
visited all 345 instructions in both streams over 1,084 cases and 6,908
helper calls. Public effects and private pointer arguments agreed.
Private stack scratch bytes still differ. The
[native fixture](../../tools/tests/game_projection_submit_15035808_native.py)
passed 1,084 cases per profile at -O0, -O2 and -O3 and rejected all six
negative controls. These were modeled tests without a hardware run.

Production Make preserved all 1,475 object hashes, ELF, binary, map and
progress CSV. Guard counts, native names, Debugger floating-point behavior
and assembly retention passed their checks. The 67,108,864-byte US ROM
matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
