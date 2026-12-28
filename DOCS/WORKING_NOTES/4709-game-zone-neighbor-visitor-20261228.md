# Game zone neighbor visitor - 2026-12-28

[visitZoneNeighbors](../../conker/src/game/generated_B3020.c#L2585) (func_1508B2A8) now names the byte used for each neighbor lookup. The explicit 0xFF mask replaces two divisions by one and preserves the late narrowing after the sentinel check. The caller func_1508B3F8 clears 32 visited bytes and supplies a root. Each visit marks its own ID before fetching the node, follows up to five edges depth first and records up to eight candidates outside the radius.

The visited byte uses ID >> 3 while the bit uses ID & 3. IDs 0 and 4 therefore collide. Signed negative counts can cause an ID store to overlap the count field, so the distance store and increment still read count separately. The native alias visitZoneNeighbors passed the isolated symbol check and the name inventory now contains 785 distinct aliases.

Run PYTHONPATH=. python3 -B -m unittest tools.tests.test_game_record_neighbor_visit_match in the project WSL environment. All 13 tests passed, including 4,096 entry cases, recursive cycles, physical aliases, guard controls and 2,304 native 32-bit graph cases at -O2. [Tools cb80141f](https://github.com/gipson-dev/64CBFD-Tools/commit/cb80141f0c95f533ae31074c6d1441db9e3faf3b) compares both source forms across all 84 raw words. Their bindings and words are unchanged. Six guards still map the bitmap address and masked ID from v0 to v1 at words 12, 13, 18, 62, 63 and 66. No new matching credit.

Direct C trials for func_15135480 retained the reversed comparison operands at words 18 and 43. Explicit selector loads after func_151D33FC recovered the length of func_151D324C but left eleven different words. Neither trial replaced production code.

Compared with 22cd52fae all 1,475 production objects stayed byte-identical. Independent and production links preserved the entire ELF including 20,292 symbols, map, binary and progress CSV. The assembly audit retained 132 entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
