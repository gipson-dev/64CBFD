# Game table loops and team counters

## Game

Four Game loops now produce retail instructions from IDO with the existing compiler profiles. The release and lookup routines pair cursor initialization with the loop opener. The byte reset moves its last scalar clear into the for-loop initializer. Grouping the score and team cursors with the do loop restores the team counter renderer's address schedule at +0x2E4 and +0x2E8.

| Routine | Descriptive name | Body words | Relocations | Removed guards | Guest cases |
| --- | --- | ---: | ---: | ---: | ---: |
| `func_150233E4` | `releaseSequenceResources` | 23 | 5 | 2 | 8 |
| `func_15010600` | `resetPairedByteArrays` | 31 | 18 | 4 | 3 |
| `func_1509CA98` | `findActiveRecordByKey` | 52 | 2 | 2 | 206 |
| `func_151E9D18` | `drawTeamCounterPanel` | 273 | 43 | 2 | 160 |

The reset retains one alignment word. The sequence cleanup visits all three records. The lookup returns the first active masked address plus one match or the sentinel 204. The HUD callers retain the same display-list pointer, vertical position and live-update argument.

## Verification

- `python3 -B scripts/verify-game-table-loops.py` checks 379 raw words and 68 bindings, linked Game code, all three-slot activity masks, byte reset boundaries, all 204 lookup positions, misses and an inactive record.
- The 160 team HUD cases cover cached totals, negative scores, team partitions, direct and player-based providers, texture selection and failed loads. SDK32 at -O0 and -O2 compared output words and adjacent sentinels with the MIPS results. Swapping team assignment failed both controls. Rendering helpers are modeled. This is command verification without a visual gameplay claim.
- The other 102 compact functions retained their raw instructions and relative relocations. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress. Existing duplicate recipe and IDO pointer warnings remain.
- All 5,919 linked C functions match without drift. The assembly inventory remains 132. The independently verified US ROM is 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,258 guarded functions use 92,606 rows. Game has 1,192, Init has 60 and Debugger has six.
