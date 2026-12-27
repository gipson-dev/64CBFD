# Scene node callbacks

The dispatcher func_15030468 calls D_800841C0 entries with a node pointer and an actor pointer. Three definitions used an integer for an unused pointer parameter. All three now match the dispatcher's function type.

| Slot | Callback | Address | Direct words | Guards removed |
| ---: | --- | --- | ---: | ---: |
| 2 | advanceMirroredNodeValue | 0x15031E2C | 20 / 20 | 12 |
| 15 | toggleTimedNodeValue | 0x150337E4 | 21 / 21 | 0 |
| 20 | rejectNodeForActorStateThree | 0x15033E00 | 10 / 10 | 0 |

Only slot 2 is a new direct match. It reads a 32-bit table entry, stores the low halfword at node + 0x18 and advances the six-step counter at node + 0x38. The indices are 0, 1, 2, 2, 1, 0. Keeping the reflected index local and incrementing the counter in place restored the register allocation and return path from [Note 87](087-game-mirrored-counter-table-update-match-20260926.md).

## Verification

Run `python3 -B scripts/verify-scene-node-callbacks.py` from the repository root under WSL with Unicorn installed. The [verifier](../../scripts/verify-scene-node-callbacks.py) recompiles the owner using the Make command and checks all three raw slots, six relocations, linked bytes, caller and dispatch entries.

- The original caller and dispatcher ran 36 guest cases across three callbacks, two gate settings and six phases with modeled external helpers.
- The SDK32 native harness made 3,584 calls at each of -O0, -O2 and -O3 with trapping UBSan. It detected three deliberate mutations. No gameplay or hardware tests ran.
- The private 40-function object and independently linked ELF matched the baseline byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions matched without drift. The inventory retained 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The remaining 90,130 guard rows cover 1,076 Game, 57 Init and one Debugger function.
