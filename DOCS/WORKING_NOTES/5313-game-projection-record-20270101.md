# Projection record scheduling

[queueActorProjection](../../conker/src/game/generated_61D10.c#L488)
(`func_15035808`) now moves the allocator result from v0 to s1 before
checking for a null record. The IDO-only label at the check recovers
word 228 (offset 0x390). The branch still exits on allocation failure
before writing the record. Sixteen other expected instructions changed
in the descriptor setup. No guard was added. Direct matches rose from
66 to 67 of 345 words, leaving 278 guards.

The raw object retained its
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
