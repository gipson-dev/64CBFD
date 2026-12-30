# Game ground contact direct match

[resolveEffectGroundContact](../../conker/src/game/translation_units/111670_ground_scatter.c#L581)
(`func_150E5810`) settles slow effects and applies restitution to bounces.
The jump to the next label keeps the plane setup inside the triangle
path during scheduling. IDO folds the jump and emits the original null
test and delay slot. This removes four guards at offsets 0x74 through
0x80 without adding instructions.

The raw function matches all 178 words and 18 relocation sites. The
720-byte slot ends in eight zero bytes. The other five functions in
the translation unit retain their raw code and relocations. The private
object and relinked ELF match the production baseline byte for byte.

The [ground contact tests](../../tools/tests/test_game_ground_contact.py)
require an empty guard list and check the linked callback, constants,
padding and code. The 336 cases cover seven normal inputs, six vertical
velocities, four restitution values and two flag masks. Native replay
uses both -O0 and -O2.

The production recount reports 5,919 linked matches with zero drift.
The rebuilt US ROM is 67,108,864 bytes with SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
