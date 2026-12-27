# Game object command queue

The [queue implementation](../../conker/src/game/generated_15AA10.c) now compiles directly across all 99 words and eight relocations. The caller in generated_156160.c checks for an empty queue before consuming an entry. The original byte pointer return and command/payload argument types remain intact.

| Function | Name | Direct words | Guards removed |
| --- | --- | ---: | ---: |
| func_1512D560 | enqueueObjectCommand | 41 | 30 |
| func_1512D604 | dequeueObjectCommand | 26 | 20 |
| func_1512D66C | resetObjectCommandQueue | 17 | 0 |
| func_1512D6B0 | isObjectCommandQueueEmpty | 15 | 9 |

The unsigned selector at object offset 0x23D indexes 0xB0-byte rows. Indexing a byte array of the row size before casting restores IDO's address calculation order. Each row has twenty active command/payload pairs, eight bytes of unknown purpose and two cursor words at 0xA8 and 0xAC. Enqueue reloads the selected row after each store. Dequeue returns the previous entry. Each cursor wraps only when its increment reaches 20.

## Verification

- The [regression](../../scripts/verify-object-command-queue.py) compares the raw compiler output and relocations with the installed object, then checks bound instructions against the linked ELF and retail image.
- The MIPS enqueue oracle checked final memory and ordered accesses for 352 cases including aliasing and invalid cursors. Invalid indices are outside the native C contract.
- Native 32-bit tests at -O0 and -O2 with undefined behavior checks each ran 5,120 enqueue/dequeue cycles over all 256 selectors and 20 valid positions. They checked the returned pointer, empty predicate, wraps, reset and surrounding memory. Gameplay and hardware were not tested.

Focused Make preserved the complete four-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,212 guard rows remain across 983 Game, 57 Init and one Debugger function. Direct matches total 4,263 Game, 435 Init and 180 Debugger.
