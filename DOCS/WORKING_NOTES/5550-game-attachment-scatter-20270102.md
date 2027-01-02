# Attachment scatter

[emitAttachmentScatter](../../conker/src/game/generated_EEE70.c#L50)
(`func_150C1A40`) now emits all 253 words directly. The attachment
helper fills a three-float array. A union exposes its X and Z components
by name for the effects and particle positions. The actor still supplies
ground height. Only raw words 165, 167, 173 and 174 changed.

The 304-byte frame, 26 relocations and three neighboring functions
stayed intact. The compiler's five literals bind to D_800A0210.
The fitted object, private ELF and linked binary matched baseline.
The map matched after normalizing private paths. Production retained
all 1,502 tracked object hashes.

[The regression test](../../tools/tests/test_game_attachment_scatter.py)
in tools commit 4427439c recompiles the owner from the Make command.
It checks the direct instructions and bindings, literal pool, dispatch
entry, calls and child height store. The separate [Note 3249](3249-game-attachment-scatter-match-20261218.md)
fixture replay exercised all 253 words in 128 guest cases and passed
128 native cases each at -O0, -O2 and -O3. Six mutations were detected.
The fixtures model helpers and use finite inputs and two selectors.
Live gameplay and hardware rendering were outside these tests.

Game reaches 4,595 direct matches. Overall 5,230 functions now match
directly, leaving 689 guarded functions and 64,808 guard rows.
