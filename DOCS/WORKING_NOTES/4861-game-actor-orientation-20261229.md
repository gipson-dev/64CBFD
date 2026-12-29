# Game actor orientation

[updateActorYawAndPitch](../../conker/src/game/generated_64120.c#L1577)
(func_1503A830) reads the timer at actor offset 0x282 before storing
the packed phase at 0x278. These distinct halfwords have no intervening
call. IDO retains the 248-byte frame and 950-word extent. Guard rows
fell from 478 to 470. Words 183, 186, 187, 190, 192, 194, 196 and 201
now match directly and no new offsets need guards.

Run `python3 -m unittest tools.tests.test_game_actor_orientation`.
[Tools 86efa0d5](https://github.com/gipson-dev/64CBFD-Tools/commit/86efa0d560d90cc3c06946ce49766515fe8190da)
selects the correct compiler command and native declaration block, pins
both IDO schedules by hash and checks all guard offsets against the raw
and fitted words and relocations. Both builds passed the 31-entry jump
table and four constant checks, 768 unpatched MIPS cases and 512 native
fixtures per profile at -O0 and -O2.

The private object and ELF matched the baseline. Production Make preserved
all 1,475 object hashes, the ELF, map, linked binary and progress CSV.
All 5,919 converted routines match. The independent US ROM check passed
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The assembly retention audit and Debugger float regression also passed.
No host-port or gameplay change was tested.
