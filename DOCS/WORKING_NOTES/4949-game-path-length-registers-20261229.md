# Game path length registers

[initializeCumulativePathLengths](../../conker/src/game/generated_49D30.c#L1102) reads a u16 key count into a signed 32-bit local, preserving the entire range and the signed count-minus-one test. Once the three deltas have been squared, the Z temporary holds X + (Y + Z) until the square root. The curve parameter remains live for the next step. An earlier experiment overwrote that parameter and was discarded.

The [original match](3002-game-cumulative-path-lengths-guarded-match-20261212.md) required 164 guard rows. Now 158 of 316 words pass through directly. Six previously guarded positions match and none were added. The 352-byte frame, coordinate array at entry SP minus 56 and all 13 raw relocation sites remain fixed.

## Verification

- Six bounded symbolic cases compared the floating-point expressions with independent signed-key coordinates. The comparison permits commutation of addition and multiplication and preserves grouping. It excludes FP traps and status flags.
- The real coordinate helper ran in 69 guest cases covering all 316 retail words. The controller replay exercised the ten-word window around the call at 0x1501D9E0 in 108 cases and 324 executions. It did not execute the full parent.
- Retail and fitted code agreed across 1,569 access cuts and 376 private storage aliases. These checks apply to the binary. The native SDK32 tests ran 160 vectors across three profiles, 1,440 positive calls and eight effective negative controls. The vector digest matched the original manifest.
- The [current verifier](../../scripts/verify-cumulative-path-lengths.py) checks fresh IDO output, relocations, guards, linked bytes and the controller call. Sixteen independent links exercised raw and fitted relocation layouts. The four compile recipes preserved neighboring functions and literal pools. The fitted owner, including all 56 neighbors, stayed byte-identical.
- Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress. The linked recount remains 5,919/5,919 with zero drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Guard rows now total 75,639, including 68,594 in Game.
