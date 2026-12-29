# Game actor command finalizer

[finalizeActorCommands](../../conker/src/game/generated_61D10.c#L71)
(func_15034860) sets the default lower bound before calculating the first
scaled value. The 405-word routine retains its 72-byte frame and all 25
relocations. Words 54 through 61 now match directly. Words 50 and 51 need
guards, reducing the total from 76 to 70. See also [the original guarded
match](1338-game-actor-command-finalizer-guarded-match-20261013.md).

Run `python3 scripts/verify-actor-command-finalizer.py` with the US build.
The verifier compares fresh IDO output against retail in 15,288 field,
selector and random-provider cases, 385 additional selector and alias cases
and 200 runs through the 119-word parent. The field suite visited 387 of
405 retail words. The oracle checks public write order, return cursor and
calls. It models the random provider and does not establish private stack
or hardware fault parity. The 32-bit native reference suite passed 4,096
vectors per profile at -O0, -O2 and -O3.

The private object and ELF matched the baseline. Production Make preserved
all 1,475 object hashes, the ELF, map, linked binary and progress CSV.
All 5,919 converted routines match. The independent US ROM check passed
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The assembly retention audit and Debugger float regression also passed.
No host-port or gameplay change was tested.
