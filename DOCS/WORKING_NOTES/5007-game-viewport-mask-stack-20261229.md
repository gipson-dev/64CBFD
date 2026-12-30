# Game viewport mask stack

[drawViewportMask](../../conker/src/game/generated_1AC2F0.c#L409) names
`func_15180580`. The direct call at ROM 0x470FC supplies the display-list
cursor and viewport index. See [Note 3586](3586-game-viewport-mask-match-20261220.md)
for the mask, sight and animation behavior.

Removing the unused padding array restored the 304-byte retail frame.
Reordering the clipping bounds and moving the center array into the mode-one
bracket block recovered nine halfword accesses, sixteen center accesses
and the seven-instruction center setup. Together with the frame allocation
and release, this removes 34 rows. The raw function still uses 989 words
and 69 relocation sites. One low-half relocation moved from word 384 to
385. Two delay instructions are still inserted to fit the 991-word slot.

The [mask test](../../tools/tests/test_game_mask_15180580.py) now checks
the frame and stack offsets directly and independently derives all 111
remaining rows. The 512 cases matched retail under unpatched MIPS and native
SDK32 at -O0 and -O2. An early animation reset broke parity as expected.
The adjacent reflected overlay and viewport caller tests passed. Texture
lookup used controlled results. No live gameplay frame was inspected.

The private object and ELF matched production. Focused Make preserved all
1,475 object hashes, map, binary, ELF and progress. The US ROM matched all
67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
