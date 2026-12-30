# Game chapter selector registers

[updateChapterSelector](../../conker/src/game/generated_20AE20.c#L661)
is the page 2 handler in [Note 3584](3584-game-chapter-selector-match-20261220.md).
IDO folds a jump at the cursor clamp and assigns the two saved registers
in retail order. All 625 raw instruction words now equal the fitted code.
The frame is 192 bytes. Of 115 relocation sites, 44 still bind the
compiler's local data section to D_8008FF24. The selector remains guarded.

The [selector regression](../../tools/tests/test_game_chapter_151df574.py)
checks the direct call, selected-scene store, raw and fitted code, every
relocation and the linked slot. The compiler data section now spans 32 bytes.
The first 16 hold the four selector fields. The neighboring offset array
contributes four signed bytes of -12 and alignment adds 12 zero bytes.
The test compares all 20 initialized bytes to the US image and checks the
remaining padding independently.

The retail and raw versions agreed on 1,024 cases. Native action and draw
traces matched at -O0, -O2 and -O3. The test detected removal of the
selected-scene write. The helpers are simulated and no gameplay run is claimed.

The other 58 functions stayed unchanged in both compiler profiles.
Private padding and linking reproduced the object and ELF. Focused Make
rebuilt the primary unit, paired profile and settings menu companion.
All 1,475 object hashes, ELF, binary, map and progress CSV were preserved.
The complete US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The PC port uses separate generated sources. No port or Release files changed.
