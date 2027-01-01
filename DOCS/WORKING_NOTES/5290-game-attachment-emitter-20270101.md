# Game attachment emitter scheduling

[updateAttachmentEmitter](../../conker/src/game/generated_1BA1D0.c#L688)
(func_1518D6E0) now emits 271 of 750 retail words directly, up from 267.
An IDO-only label after the X offset store moves the radius negation for Y
from word 597 to 602. The multiply, pipeline delay, second multiply and X
store at +0x954 through +0x960 now match directly. The following two words
still require guards for the stack reload and the Y calculation.

The 416-byte frame, 41 target bindings and 60 other functions in the base
object are unchanged. The separate paired and branch builds supply other
functions. The [emitter regression test](../../tools/tests/test_game_attachment_emitter_1518d6e0.py)
selects the base object explicitly and derives the remaining 479 rows.
It compares 2,048 guest cases with retail, covering 743 instruction
positions and 35,394 helper calls. Native checks cover 512 cases each at
-O0, -O2 and -O3.

All 1,475 production objects, ELF, binary, map and progress matched
5723866b0. The 67,108,864-byte US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
