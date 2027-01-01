# Game actor speed scheduling

[updateActorMovementAndTilt](../../conker/src/game_77AD0.c#L2826)
continues [Note 5259](5259-game-actor-tilt-20261231.md).
An IDO-only label separates displacement calculation from the speed
measurement. IDO now holds zero in f16 and uses f2, f14 and f12 for
the displacement components. The water path emits both retail branches
directly. It recovers 25 words while 20 earlier instructions need new
register or scheduling guards. Direct matches rise from 659 to 664 of
749. All three compiler profiles preserve the 56 neighboring functions.
The primary object retains its 152-byte frame and 69 relocations.

The movement regression in tools/tests/test_game_actor_movement_15051558.py
regenerates all 85 rows and checks the caller and linked slot.
The 2,048 guest cases cover 745 retail words and 10,091 modeled calls.
Native replay passed 512 cases at each of -O0 and -O2. Jump timing,
ground tilt and water tilt mutations all changed the output.
Live gameplay was not tested.

Production checks in conker/build/asm-5310-private compare 1,475 objects,
ELF, binary, map and progress against 69725f1e9.
The US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
