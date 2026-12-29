# Game highest triangle direct match

[findHighestTriangleAtOrBelowPoint](../../conker/src/game/generated_71820.c#L470) (func_150450CC) now emits all 144 words and the original relocation records directly. Declaring the vertex pointer inside the three-vertex loop moves the result cursor increment to the branch delay slot. The six guards from [Note 4882](4882-game-highest-triangle-metadata-20261229.md) are gone. All 42 neighboring functions stayed unchanged.

The [regression](../../scripts/verify-highest-triangle.py) requires direct equality and an empty guard list. The private harness compared prior raw, new raw and fitted versions across 11,742 guest executions and 24 rebases. The connected caller passed 1,296 cases. Each of -O0, -O2 and -O3 passed 3,866 native cases and 12 mutation controls. Historical inputs were redirected to current builds and mutation expressions used current variable names. Spatial helpers remain modeled.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
