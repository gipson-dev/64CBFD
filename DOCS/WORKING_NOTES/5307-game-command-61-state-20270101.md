# Game command 61 state scheduling

[runCommand61ActorEffect](../../conker/src/game_981E0.c#L2149)
continues [Note 3926](3926-game-command-61-actor-effect-20261223.md).
On the type 0x28 path an IDO-only label separates mode selection
from loading the linked actor state. Only words 52 and 53 exchange
places. Word 53 now matches directly, bringing the total to 97 of 228.
The earlier actor spill still differs. The frame remains 176 bytes,
with 45 relocations and 325 unchanged neighboring functions.

[The regression](../../scripts/verify-command-61-actor-effect.py)
checks both words, the 131 guard pairs, linked slot, callback table
and dispatch window. Private tests replayed 512 cases through the
retail dispatcher with the real MIPS actor lookup. Retail, raw and
fitted outputs agreed. Native runs at -O0, -O2 and -O3 each matched
512 cases and detected changes to the partner slot limit and random
modulus. Other providers were simulated. Gameplay was not tested.

Production checks in conker/build/asm-5313-private compare 1,475
objects, ELF, binary, map and progress against 6fdcd1920.
The US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
