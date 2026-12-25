# Depth sample removal and group actor restoration

The unguarded count advanced to 4,415 of 5,919 (74.59%). The remaining 95,715 guard rows cover 1,504 C functions. At this denominator 25 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1517E134 | 30 | 3 | 1 | unlinkAndFreeDepthSampleRecord |
| func_15022398 | 100 | 18 | 100 | restoreGroupRecordActor |

Both callers in game_16DC80.c pass a record from offset 0x154 and the actor. The unlink routine overwrites its second argument with the list head before comparison, preserving the two-argument ABI and eliminating the unused argument spill. A missing record returns without freeing anything.

func_15022848 calls the actor restoration routine for each active entry. Direct indexing of the eight-byte records and comparing the table base against the selected group slot recover the retail branch order. Only state 3 transitions to 0 or 4. If the actor is missing, a valid key allows a spawn attempt followed by a second lookup.

Run python3 -B scripts/verify-depth-list-and-group-actor.py for compiler verification and 23 cases on each of the retail and linked images. Run python3 -B scripts/verify-native-depth-list-and-group-actor.py for the same cases at O0, O2 and O3. Modeled helpers check unlink and free behavior, disabled and wrong-type records, state and flag changes, failed lookups and spawn outcomes. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
