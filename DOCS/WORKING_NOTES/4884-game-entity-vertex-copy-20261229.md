# Game entity vertex copy

The [four queries](../../conker/src/game/generated_71820.c#L669) now read each vertex pointer directly from the cached triangle. IDO emits the first 84 words of each routine exactly, including the cursor update in the loop delay slot. The last pair writes state 3 after checking the entity flag, matching the retail access order. Both context-2 queries retain their late reloads.

| US function | Native name | Guards before | Guards after |
| --- | --- | ---: | ---: |
| func_15045880 | findLowestContext2EntityTriangle | 55 | 39 |
| func_15045AE4 | findHighestContext2EntityTriangle | 57 | 41 |
| func_15045D48 | findLowestEntityTriangle | 33 | 7 |
| func_15045F8C | findHighestEntityTriangle | 35 | 7 |

Compared with [Note 4883](4883-game-entity-triangle-pairs-20261229.md), 86 offsets now match directly and eight remaining rows have new expected words. No new offsets or relocation changes were needed. All 39 neighbors stayed identical. The [regression](../../scripts/verify-highest-triangle.py) checks the direct prefix, the stack slot and the remaining guard offsets. Only the entity address calculation at words 84 through 90 remains guarded in the last pair. The four functions now emit 502 of 596 words directly.

The private harness used the prior raw owner, new raw owner and fitted owner in place of archived fixtures. All 10,848 guest cases, 96 rebases and 2,646 caller runs passed. Native checks used the renamed candidate index in the signedness mutation. Each of -O0, -O2 and -O3 passed 3,456 cases and 48 controls across both pairs. Spatial helpers remain modeled.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
