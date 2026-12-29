# Game material tile animation

[animateMaterialTile](../../conker/src/game/generated_105760.c#L13) (func_150D82BC) emits all 71 words and four relocations directly. The callback indexes the first tile-size command, captures its word and adds the previous 12-bit S coordinate only when the truncated offset is negative. This keeps the original signed shift and removes all nine register guards from [Note 2103](2103-game-material-tile-animation-guarded-match-20261105.md). The second command word remains untouched.

## Verification

Run `python3 -B scripts/verify-material-tile-transition.py` in WSL after a US build. The [shared verifier](../../scripts/verify-material-tile-transition.py) compiles the owner once and checks both this callback and [the adjacent transition](4814-game-material-tile-transition-direct-20261229.md). It compares raw and fitted code and bindings, linked slots, retail bytes and callback entries 1 and 19 in the ELF and US image.

The Note 2103 tests 02 through 06 ran privately with the current source and objects. The stride and mask negative controls were adapted to the indexed command and offset variable. Independent fitting and production checks replaced the original placeholder-based comparisons.

- 592 guest cases per body covered 70 reachable words, including the inclusive animation window and negative offsets. Six alias cases and 43 memory access cuts passed.
- The original 11-word dispatch window passed six cases per body. Nine GNU links exercised three address layouts.
- Each 32-bit native profile at -O0, -O2 and -O3 passed 3,200 executions with UBSan. All ten mutations were detected under both IDO and native tests. No live gameplay test was performed.

Independent fitting reproduced the entire nine-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
