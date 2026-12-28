# Game actor selection spills - 2026-12-28

[selectFallbackActor](../../conker/src/game/generated_64120.c#L759) (func_150380C0) now emits 232 of 234 retail words directly, up from 230 in [Note 3068](3068-game-actor-selection-query-match-20261215.md). All 15 relocations match.

The query compares actor links in both directions. Computing the candidate's one-based number at loop entry gives the next index its retail home at sp+0x44 across func_15037698. Words 177 and 188 now match. The actor pointer still uses sp+0x48 instead of sp+0x50. Only words 178 and 189 need guards. No other operations use the two pointer slots. Caching the source actor explicitly grew the frame from 128 to 136 bytes in the tested variant.

Run python3 -B -m unittest tools.tests.test_game_actor_selection_query from the repository root. The updated test selects the owner independently of the separate angle constant compilation. All five tests passed, including 256 guest cases with both raw and retail instructions, 64 caller cases, four negative controls and 256 native cases per profile at -O0, -O2 and -O3. The naming audit verified 801 symbols.

Against c0141fdc0, the other 17 routines in the main raw object retained code and bindings. The independent and production links preserved all 1,475 fitted objects, ELF with 20,292 symbols, map, binary, progress CSV and Make plan. All 5,919 linked functions match without drift. The inventory retained 132 assembly entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
