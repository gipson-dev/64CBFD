# Game height and joint query schedules

| Query | Direct body words | Remaining guards |
| --- | ---: | ---: |
| [Nearest height](../../conker/src/game/generated_131A90.c#L32) | 151 to 163 of 272 | 121 to 109 |
| [Joint ray](../../conker/src/game/generated_AE1D0.c#L107) | 176 to 186 of 266 | 90 to 80 |

Both functions keep their 224-byte frames and 12 relocation positions each. IDO folds the new jumps at the height scan and nearest selection, and between the ray entry and exit stores.

## Nearest height

The [Note 2573](2573-game-nearest-height-guarded-byte-match-20261119.md) register relation checked all 272 words, including ordered memory and floating-point effects. The guest replay ran 494 cases per stream, 38 original caller scenarios and the query capacity checks. Native tests passed 419 cases and eight mutation controls per profile at -O0, -O2 and -O3. The three slot padding words are unchanged.

## Joint ray

The [Note 3881](3881-game-joint-ray-query-20261223.md) replay compared retail, raw and fitted code through the caller setup. Each ran 1,024 synthetic cases and 207 cases using the original actor mappings, with 138 hits in the latter set. Native tests passed 2,048 cases and two mutation controls each at -O0 and -O2.

The existing -O2 warning about a possibly uninitialized selected index remains. The sole direct caller passes sp+0x114 as the distinct distance output at 0x15081A38. The callee initializes it to -1, assigns the index when updating the distance, and returns before reading the index on a miss. This reasoning assumes the observed caller layout.

## Production

The other seven raw functions and both complete fitted objects stayed unchanged. The private link and production ELF matched the baseline. Production Make preserved 1,475 object hashes, map, binary and progress CSV. All 5,919 converted functions match without drift. The 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

All 22 removed guards modified instructions. Guard-free coverage remains 5,086 of 5,919. Assembly and host code are unchanged.
