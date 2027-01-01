# Short segment quad

[buildShortSegmentQuad](../../conker/src/game/generated_176A00.c#L483)
(`func_1514A6A0`) now matches all 303 words and five relocation sites
directly from C. Declaring factor inside the short-distance branch fixed
the scheduling of the two stores described in
[Note 3261](3261-game-short-segment-quad-match-20261218.md).
Declaring endScale before fresh restored the four remaining stack offsets.
All calculations, including the rounding-sensitive adjustment, are unchanged.

The raw object comparison found the expected 11 changed words and identical
relocations. All 33 other bodies in the primary compiler object stayed fixed.
Only the quad digest changed in the radial burst literal manifest.
Production Make verified the shared pool and both split objects.

[The quad suite](../../tools/tests/test_game_endpoint_quad.py) passed 13 tests.
The new check compares unpadded IDO code and relocations against production.
The inherited ledger check requires zero guards. The slot 4 dispatch replay
covered all 303 words across 128 cases. The native fixture passed at -O0,
-O2 and -O3 and rejected six mutations.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
