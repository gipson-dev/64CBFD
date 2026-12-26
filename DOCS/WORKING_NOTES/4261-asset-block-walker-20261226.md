# Asset block walker

## Game

`func_15015920` (`loadAssetBlocks`) now emits all 70 words and six relocations directly from C. The previous [asset walker recovery](2124-game-asset-block-walker-match-and-startup-selector-abi-20261106.md) required a register operand swap on the unsigned addition at +0xC0. Using a 32-bit address and accumulating the big-endian length in byte order gives IDO the original ADDU. The length is still read after the consumer call. Address calculations retain unsigned wrap and the original allocation is freed.

## Verification

- `scripts/verify-asset-block-walker.py` compares the retail stream, original assembly, compact IDO output and production object. All 70 instructions were exercised across 2,588 guest cases. Further checks covered 120 alias cases, 120 fault prefixes, 128 startup call windows and 288 consumer cases. These reached 261 of the consumer's 273 words. No additional consumer credit is claimed.
- Native SDK32 checks passed 7,326 calls across direct and callback paths at -O0, -O2 and -O3. The negative controls failed as expected.
- Both neighboring compact functions retained their instructions and relative relocations. Production Make preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C slots match without drift. The 132 assembly slots are unchanged. The complete 67,108,864-byte US ROM reproduced SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,290 guarded functions use 92,728 rows.
