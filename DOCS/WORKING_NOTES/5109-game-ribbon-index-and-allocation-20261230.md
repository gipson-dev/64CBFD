# Game ribbon index and allocation

[drawParticleRingRibbon](../../conker/src/game/generated_E1280.c#L277)
(`func_150B4710`) now matches 350 of 596 words directly, up from 295 in
[Note 5108](5108-game-ribbon-fades-20261230.md). The two changes reduced
the guard count from 301 to 289 and then to 246. Neither added a guard site.

The backward fade has its own index. Each loop decrements the remaining
count before stepping its index. The termination test still follows the
wrap check. The native [fade test](../../scripts/verify-ribbon-fades.py)
uses these declarations and checks 28,400 cases at each of -O0, -O2 and -O3.

Each ring entry needs two 16-byte vertices. Expressing the allocation in
vertices and adding the view stride to the base before the eye offset gives
IDO the retail allocation sequence. Only six of the first 153 words differ.
They form three temporary register pairs at word indices 62/64, 69/72 and
147/148. The tools test checks the complete opening after mapping those
pairs and verifies the draw loop separately.

Run `python3 -m unittest -v tools.tests.test_game_ribbon_150b4710_study`
under WSL with Unicorn. Both versions passed 256 guest comparisons against
retail. The padder rejected ten stale-word probes for the index change and
thirteen for the allocation change. The frame is still 288 bytes and the
other nine functions in the object are unchanged.

Both production rebuilds preserved 1,475 object hashes, the baseline ELF
and 5,919 linked matches with zero drift. Both US ROM checks reproduced
67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
