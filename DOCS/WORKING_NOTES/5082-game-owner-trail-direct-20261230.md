# Game owner trail direct match

[emitOwnerTrailParticles](../../conker/src/game/generated_1028F0.c#L93)
is `func_150D54C8`, the type 56 callback. IDO folds the jump before the
accumulator decrement, keeping the payload in s1 and the owner in s2.
The compiler now matches all 297 words and 37 relocations with a
272-byte frame. All 19 guards are gone.

The [trail regression](../../tools/tests/test_game_owner_trail_particle_emitter.py)
and [edge regression](../../tools/tests/test_game_edge_particle_emitter.py)
share the [Make compiler helper](../../tools/tests/particle_emitter_object.py).
The trail test checks ten literals, the raw and fitted code, retail slot,
constructor, dispatch table and caller. All 451 guest cases passed.
The native SDK32 fixture checked 126 cases at each of -O0, -O2 and -O3.
The helpers are simulated and no gameplay run is claimed.

The other 16 functions stayed unchanged in both profiles. Private padding
and linking reproduced the baseline object and ELF. Focused Make retained
all 1,475 object hashes, ELF, map, binary and progress CSV. The complete
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
No PC port or Release files changed.
