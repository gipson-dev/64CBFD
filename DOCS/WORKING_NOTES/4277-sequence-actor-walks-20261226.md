# Sequence actor walks

## Game

Three sequence routines in `generated_49D30.c` now compile directly with the existing IDO no-unroll profile. The actor pool spans 25 records of 812 bytes each. The slot completion routine calls the refresh directly, including repeat passes while pending and available. Camera reset filters the live pool after command submission. All three retain their original single signed argument and void return.

| Function | Descriptive name | Words | Relocations | Guards removed | Guest cases |
| --- | --- | ---: | ---: | ---: | ---: |
| `func_1501DE18` | `refreshSequenceSlotActors` | 59 | 17 | 3 | 918 |
| `func_1501DF04` | `completeSequenceSlot` | 86 | 30 | 2 | 512 |
| `func_1501EA18` | `resetSequenceCameraAndActors` | 136 | 49 | 2 | 608 |

A single for-loop header recovers the pointer, index and limit schedule in the refresh. Keeping the actor assignment and do-loop opener on the same line lets IDO set up the start and end addresses in retail order in both remaining routines. These replace the scheduling corrections in notes 1917, 2999 and 2998.

## Verification

- `python3 -B scripts/verify-sequence-actor-walks.py` verifies the raw slots, relocations and linked Game code and data. The guest models cover 2,038 cases plus 16 completion cases connected to the real refresh. Other helpers are modeled.
- Guest execution visited 280 of 281 words. The store at 0x1501EB58 duplicates the BNEL delay slot at 0x1501EB44. The taken path lands at 0x1501EB5C and the other path branches over the duplicate to 0x1501EB60. The test checks this exact sequence and the missing word.
- The SDK32 driver ran 200 connected cases at each of -O0 and -O2 with modeled helpers. Both profiles detected a shortened 24-actor refresh.
- All 54 other compact functions retained instructions and relative relocations. Both production compiler profiles ran. All 1,475 object hashes and the ELF, map, binary and progress files stayed unchanged. Existing duplicate recipe warnings remain.
- All 5,919 linked C functions match without drift. Assembly inventory remains 132. The independently verified US ROM is 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,268 guarded functions use 92,629 rows. Game has 1,201, Init has 61 and Debugger has six.
