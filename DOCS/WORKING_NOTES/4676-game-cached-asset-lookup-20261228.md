# Game cached asset lookup - 2026-12-28

[lookupCachedAssetOffset](../../conker/src/game_57FA0.c#L65) (func_1502AC88) emits all 159 words and 20 relocations directly, retaining the 160-byte frame. This removes the 12 miss-path guards from [Note 996](996-game-cached-lookup-frame-and-guarded-miss-path-match-20261005.md).

The 64-byte buffer has eight-byte alignment. Adding eight to its address and clearing the four low bits selects the first 16-byte boundary in either stack phase. Integer address addition after DMA recovers the retail load order. Hits still rotate the first matching record to the end, update its generation and read the offset after writing the descriptor.

## Verification

- [The owner verifier](../../scripts/verify-cached-asset-lookup.py) compares the raw Make-profile object and fitted slot, checks zero guards and verifies the linked US lookup, seven caller bodies and their call relocations.
- The cached lookup, asset table and offset relocation suites passed 28 tests. The 11,088 connected guest cases visited 158 of 159 lookup words and 53 installer words. DMA and copy helpers were modeled.
- Six focused SDK32 tests passed at -O0, -O2 and -O3, including the 1,056-case hit alias matrix. The original connected loader fixture placed its mock root at 0x0804B208 at -O0 and failed its own alignment check. The test now explicitly aligns the mock root to 16 bytes. No gameplay or hardware test ran.
- The Debugger func_16000F8C exponent and signed-zero trials did not reduce the five remaining register differences.
- The independently predicted object and ELF were identical to production. All 1,475 object hashes, 20,292 ELF symbols, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift and the inventory retained 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
