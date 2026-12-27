# Actor slot exchange stack offsets

`func_15062800` (`exchangeActorSlots`) now computes both physical slot indices immediately after the three record copies. IDO saves the source index at sp+48 and the destination index at sp+44 across the subsequent helper calls. All 16 accesses to these two values now match directly. The record swap, camera assignments, link repair, interface and 888-byte frame described in [Note 3899](3899-game-actor-slot-exchange-20261223.md) are unchanged.

The guard count falls from 47 to 31. Thirty-one remaining guards adjust the stack locations of the one-based IDs, eleven exchange registers for slot data and camera offsets, and four adjust the loop stride and bound. Run `python3 -B scripts/verify-game-actor-slot-exchange.py` under WSL to check fresh compiler output, those guard mappings, 15 relocation sites, all 177 linked words and the caller window at 0x1508EA84.

Separate private MIPS tests exercised all 600 ordered pairs of distinct slots through the original call and delay slot. Retail, raw IDO and padded code agreed with the model on the complete actor table, cameras, attachments and helper calls. The tests executed the original bcopy and intercepted the five other helpers. Native 32-bit tests passed the 600 cases at each of -O0, -O2 and -O3 and rejected changes to the scan bound, reverse-link threshold and link comparison. Live gameplay was not tested.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,604 guard rows remain across 1,163 functions, including 1,105 Game, 57 Init and one Debugger function.
