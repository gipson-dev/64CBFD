# Game random target loads

[Update random target tracks](../../conker/src/game/generated_1BA1D0.c#L1364) keeps the byte-pointer callback ABI and the three timer-driven tracks from [Note 2720](2720-game-random-targets-callback-match-20261126.md). IDO folds the jump to the adjacent label after the split timer branch. This keeps the target block address available for the blend and the next timer. Direct output improved from 107 to 119 of 121 words. All 20 relocation positions now match directly.

The two remaining guards swap independent reads at +0xA8 and +0xAC. Retail reads the split target before the current value. The arithmetic and write order agree. Raw fault order can differ.

## Verification

- The private build preserved all 60 raw neighbors across the regular, paired and branch profiles. The final object and private ELF matched the baseline byte for byte.
- The guest harness from Note 2720 used the current raw object, fitted object, baseline object, private ELF and retail bytes at 0x1BC650. Each ran 1,096 cases covering all 121 words. Four retail-equivalent streams also agreed at 144 fault boundaries.
- The 32-bit native harness ran 4,096 cases each at -O0, -O2 and -O3. All eight mutation controls were detected.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions match with zero drift. The independent US ROM check passed for 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
- The 12 removed rows all modified instructions. Guard-free coverage stays at 5,086 of 5,919. The Debugger has zero guards. No assembly or port code changed.

## Follow-up

A separate private trial reduced the raw differences for `func_1518E73C` from nine to three but shortened neighboring `func_1518EB10` from 1,092 to 1,076 bytes in two compiler profiles. Leave that trial out until the neighbor is stable.
