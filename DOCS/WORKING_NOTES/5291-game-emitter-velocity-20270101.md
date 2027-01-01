# Game emitter velocity scheduling

[updateAttachmentEmitter](../../conker/src/game/generated_1BA1D0.c#L688)
now emits 301 of 750 retail words directly, up from 271 in [Note 5290](5290-game-attachment-emitter-20270101.md).
The IDO-only label with an empty statement delays the Y velocity reset until after
the horizontal clamps. A label directly on the assignment changed the size of
func_1518EB10. The empty statement preserves all 60 neighbors.

Words 295 through 322, 324 and 328 now match directly. Three other raw words
changed within the same interval and still need guards. The [replay test](../../tools/tests/test_game_attachment_emitter_1518d6e0.py)
derives all 449 remaining rows, retaining the 416-byte frame and 41 bindings.

Guest replay matched 2,048 cases with 35,394 helper calls and 743 retail
instruction positions. Both images executed 34 of 36 positions in words
294 through 329. The duplicate comparisons at 301 and 320 have no incoming
branches. Each follows an unconditional branch and its delay slot, and the
conditional path jumps over the duplicate. Native tests passed 512 cases
each at -O0, -O2 and -O3.

All 1,475 production objects, ELF, binary, map and progress matched 5cda7fb73.
The 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
