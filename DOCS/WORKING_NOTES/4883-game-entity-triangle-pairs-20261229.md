# Game entity triangle pairs

The [four queries](../../conker/src/game/generated_71820.c#L669) use separate candidate and vertex indices and a vertex pointer local to the copy loop. The context-2 pair names the initial entity index and preserves the late reload of the flag owner. The other pair scopes the metadata index to the table lookup and combines the two flag reads.

| US function | Native name | Guards before | Guards after |
| --- | --- | ---: | ---: |
| func_15045880 | findLowestContext2EntityTriangle | 72 | 55 |
| func_15045AE4 | findHighestContext2EntityTriangle | 74 | 57 |
| func_15045D48 | findLowestEntityTriangle | 52 | 33 |
| func_15045F8C | findHighestEntityTriangle | 54 | 35 |

Across 596 words, 78 sites became direct and six now need guards (words 90 and 108 in each context-2 query and word 116 in each other query). The raw context-2 metadata relocation moves from retail word 98 to 97. The fitted objects restore the original binding. All 39 neighboring functions stayed identical.

An earlier candidate saved the selected index at sp+0x24. A guest case with zero candidates and a helper writing selection zero at sp+0x20 caught the difference. Declaring count before selected restored the required spill and reload in the 40-byte frame. The [regression check](../../scripts/verify-highest-triangle.py) rebuilds the owner and verifies these instructions, guard words and relocations, linked slots and 904 raw cases per query.

The private harness used the prior raw owner, new raw owner and fitted owner in place of archived fixtures. All 10,848 guest cases, 96 rebases and 2,646 caller runs passed. Native checks used the renamed candidate index in the signedness mutation. Each of -O0, -O2 and -O3 passed 3,456 cases and 48 controls across both pairs. Spatial helpers remain modeled.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
