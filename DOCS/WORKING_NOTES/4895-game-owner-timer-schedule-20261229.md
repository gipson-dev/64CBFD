# Game owner timer schedule

[dispatchOwnerTimerEvent](../../conker/src/game/generated_1BA1D0.c#L2500) (func_15191980) now emits 40 of 65 words directly, up from 36 in [Note 4833](4833-game-owner-timer-event-20261229.md). It retains 25 guards and all three direct call relocations.

On command 0x0D, set the flag before assigning the timer in C. The fields are distinct and nonvolatile. IDO still stores the timer before the flags. The compiler now selects the retail registers at words 20 through 23. The same register changes affect the raw delay slots at words 14 and 25. Their existing guards now expect the new registers. No new offsets are guarded. The other 60 functions retained their instructions and relocations in each of the three compiler profiles.

Run [verify-owner-timer-event.py](../../scripts/verify-owner-timer-event.py) with --replay after building. All 256 commands, four owner matching combinations and two stack alignments passed for retail, raw and fitted streams. Coverage reached 63 words. The two unvisited scheduling words remain at +0x6C and +0xC0. Fault checks apply to retail only. Native checks passed 4,096 cases each at -O0, -O2 and -O3. Eight historical negative controls failed as expected. The neighboring release callback passed its replay. Existing duplicate Make recipe warnings remain.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
