# Game scene loader scheduling

[loadScenePlacements](../../conker/src/game_30E90.c#L88) is the opt-in
native name for `func_150039E0`. The transform flag selects private vertex
buffers or shared original geometry. Testing the comparison result explicitly
keeps IDO's temporary registers in retail order after the branch. The later
reload at word 627 still needs a register adjustment.

Compared with [Note 3593](3593-game-scene-placement-loader-match-20261220.md),
direct matches increased from 509 to 563 of 741 words. The frame remains
184 bytes and the 90 relocation sites are unchanged from the previous
compiler output. The ledger lost 54 rows with no additions or rewrites.

The [scene loader test](../../tools/tests/test_game_scene_loader_150039e0.py)
derives all remaining guards and checks the caller and linked bytes. The raw
routine agreed with retail in 1,024 guest cases covering 732 instruction
positions and 35,124 helper calls. Native -O0 and -O2 each passed 512 cases.
All five negative controls were detected, including the inverted flag test.

Private and production builds preserved the object and ELF. All 1,475 object
hashes, the map, binary and progress CSV stayed unchanged. All 5,919 converted
functions match at link time. The 67,108,864-byte US ROM passed verification
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
