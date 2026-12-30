# Game slot effect probe copy

[updateSlotEffect27](../../conker/src/game/generated_1104D0.c#L254)
is the callback at slot 0x27. IDO folds the jump between computing
the third probe coordinate and copying the vertex. All 22 words at
indices 247 through 268 now match directly. The bound raw bytes outside
that interval stayed identical. The function now emits 530 of 566 words
directly with a 472-byte frame and 45 relocation sites.

The [slot effect regression](../../tools/tests/test_game_slot_effect_150e3738.py)
checks the raw digest, the direct copy, the remaining 36 scheduled words,
the two scale constants and the secondary emission loop. The US reference,
raw and fitted routines agreed across 512 guest cases. Native snapshots
and call arguments matched at -O0, -O2 and -O3. Altering the timer broke
case 2 as expected. The helper fixtures do not establish gameplay behavior.

All 12 neighbors retained their code and relocations. Private padding
and linking reproduced the object and ELF. Focused Make retained all
1,475 object hashes, ELF, binary, map and progress CSV. The complete
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The PC port uses separate generated code. No port or Release files changed.
