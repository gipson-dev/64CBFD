# Game mesh ripple scheduling

[updateMeshRipple](../../conker/src/game/generated_142560.c#L2405)
is the preset 34 callback described in [Note 3529](3529-game-mesh-ripple-match-20261220.md).
IDO folds a jump after the amplitude decay and before the wave sample.
The raw compiler emits 401 of 446 words directly. The 296-byte frame and
23 relocation sites stayed intact. The 45 residual guards include one
updated expected word at offset 0x374. No guard touches a relocation.

The [native check](../../tools/tests/game_mesh_ripple_1511a838_native.py)
verifies the pointer at ROM offset 0x22D8E8 and both indirect calls at
0x15113EE8 and 0x15113FC0. Both load the callback at +0x38 and pass
the mesh in a0. The fixture covers setup, shared phases, pinned vertices,
decay and deactivation in three consecutive updates at -O0, -O2 and -O3.
The [guest check](../../tools/tests/game_mesh_ripple_1511a838_guest.py)
compared 1,024 raw and retail runs and rejected a wrong allocation size.
Helper calls were simulated. Gameplay was outside the test.

The primary unit retained all 80 neighboring functions. Private padding
and linking reproduced the object and ELF. Focused Make rebuilt the
primary unit and the scene sound, wave surface and angle motion companions.
All 1,475 object hashes, ELF, binary, map and progress CSV were preserved.
The complete US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The PC port uses separate generated code. No port or Release files changed.
