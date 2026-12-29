# Game animation event walker direct match

[dispatchDueAnimationEvents](../../conker/src/game_981E0.c#L109) (func_1506AD30) now emits all 145 words and 20 relocation records directly. Scoping the command byte to the dispatch block gives IDO the retail s3 and s4 allocation without changing the 80-byte frame. The eight guards from [Note 4687](4687-game-animation-event-walker-scheduling-20261228.md) are gone. All 325 neighboring raw functions retained their bytes and relocations.

The [regression](../../scripts/verify-animation-event-walker-scheduling.py) requires direct equality and no guard rows. The [guest fixture](https://github.com/gipson-dev/64CBFD-Tools/blob/5fdda3504f2edf8d28a6b742e0d82ee39fb560c2/tests/game_animation_event_walker_1506ad30_match_guest.py) retains its historical inequality check by default. The new direct mode requires identical streams. Four wrong stream combinations failed as expected.

The 926 guest cases covered 144 reachable words, all 256 mode and cursor bytes and 156 modeled callback targets. Three parents exercised four sites in 1,536 caller cases. Native SDK32 tests passed 926 cases each at -O0, -O2 and -O3 and rejected five mutations. The tests use local N297 and N298 fixtures. Existing Make recipe and IDO warnings remain.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
