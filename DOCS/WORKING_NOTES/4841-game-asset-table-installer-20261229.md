# Game asset table installer

[installAssetTablePairs](../../conker/src/game_57FA0.c#L44) (func_1502AB04) shifts the 16-entry cache and fills its tail with offset and descriptor pairs. [lookupCachedAssetOffset](../../conker/src/game_57FA0.c#L105) passes two pairs from its aligned DMA buffer on a miss.

IDO 5.3 emits all 97 words and nine relocations directly with a two-word assignment. In both loops the offset store precedes the descriptor load. This ordering is compiler-specific. Native builds keep two scalar statements because a partially overlapping aggregate assignment can lose that ordering. For example, with one pair starting at cache word 61 the descriptor must read the newly written word 62. The previous aggregate counterexample remains in the tests.

## Verification

With tools f3b39bec and a US build, run `python3 -B scripts/verify-asset-table-installer.py`. The verifier compares the raw and fitted payloads, linked slot and retail bytes at 0x57FB4. It checks every instruction across 2,550 guest cases with a bounded bcopy callback. The native body matched the resulting cache in 7,650 comparisons at O0, O2 and O3. The cache installer candidate, match and asset table lookup suites passed all 25 tests. Gameplay was not exercised.

The independent 15-function object and ELF matched the baseline. Production preserved all 1,475 object hashes, ELF, map, binary and progress. All 5,919 converted functions match without drift. The assembly inventory, native names and Debugger float regression passed. Both partial Debugger guard removals still fail. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
