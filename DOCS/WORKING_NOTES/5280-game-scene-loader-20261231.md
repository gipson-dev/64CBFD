# Game scene loader scheduling - 2026-12-31

[loadScenePlacements](../../conker/src/game_30E90.c#L88) (`func_150039E0`)
initializes special before shared. IDO moves the stack clear ahead of
the register clear. Only words 100 and 101 change in the raw function.
Word 101 now matches directly. The guard at offset 0x190 expects the
stack clear and the guard at 0x194 is gone. The 184-byte frame, 90
relocations and eight neighboring function entries are unchanged.

Compared with [Note 4996](4996-game-scene-loader-scheduling-20261229.md),
564 of 741 words match directly and 177 guards remain.
The [scene loader test](../../tools/tests/test_game_scene_loader_150039e0.py)
derives the schedule, checks the caller and compares the fitted bytes
with retail. The guest comparison passed 1,024 cases covering 732
instruction positions and 35,124 helper calls. Native tests passed 512
cases each at -O0 and -O2.

All 1,475 production objects, ELF, map, binary and progress CSV stayed
byte-identical to 952f3fc39. The linked count remains 5,919 of 5,919.
The 67,108,864-byte US ROM passed SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The ledger maps to 740 Game and 47 Init functions with no Debugger rows.
