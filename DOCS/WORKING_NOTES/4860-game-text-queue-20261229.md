# Game text queue

[drawQueuedTextAndIcons](../../conker/src/game_70200.c#L254)
(func_15043384) takes the queue head before incrementing the animation
counter. IDO now reads the counter and head before storing the new counter,
as retail does. The increment still runs with an empty queue. The 415-word
routine retains its 232-byte frame. The revised schedule matches 320 words
directly, up from 314. The remaining 95 guards include register changes
and the separate retail counter load and store addresses.

Run `python3 -m unittest tools.tests.test_game_text_queue_15043384`.
[Tools 70cf5181](https://github.com/gipson-dev/64CBFD-Tools/commit/70cf51811bcb00ee295a7ece53ae256ffc5f2a19)
pins both compiler schedules and corrects the native renderer stub to take
the production byte pointer and byte color channels. Both versions passed
the independent schedule derivation, three retail caller checks, 179 guest
fixtures, 179 native fixtures per profile at -O0 and -O2, and seven native
mutation controls. Run against a completed ELF after linking.

The private object and ELF matched the baseline. Production Make preserved
all 1,475 object hashes, the ELF, map, linked binary and progress CSV.
All 5,919 converted routines match. The independent US ROM check passed
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The assembly retention audit and Debugger float regression also passed.
No host-port or gameplay change was tested.
