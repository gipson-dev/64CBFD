# Game animation sound scheduling - 2027-01-01

[dispatchAnimationSound](../../conker/src/game_981E0.c#L615)
(`func_1506BF5C`) uses an IDO-only label after the surface query.
The compiler now reloads the saved value from stack offset 0x4C at word 71, before
testing the surface type. The actor filter and sound calls are unchanged.

Compared with [Note 5069](5069-game-animation-sound-schedule-20261230.md),
the raw routine matches 73 of 244 words directly, leaving 171 guards.
No new guard offsets were added. All 325 neighboring raw functions
retained their bytes and relocation bindings.

Both retail calls at 0x1506BF44 and 0x1506C400 still target this function.
Raw and retail MIPS agreed on 4,096 commands covering 221 instruction
positions. The [native dispatch test](../../tools/tests/test_game_animation_sound_dispatch.py)
passed with the same 4,096 inputs at -O0, -O2 and -O3. Sound helpers
were modeled. Playback and gameplay were not tested.

All 1,475 production objects, ELF, map, binary and progress CSV stayed
byte-identical to db00bbaed. All 5,919 linked functions match.
The 67,108,864-byte US ROM passed SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
