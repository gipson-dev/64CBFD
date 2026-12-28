# Game color effect initializer - 2026-12-28

[appendColorEffect](../../conker/src/game/generated_1B5370.c#L31) (func_15187EC0) emits all 52 words and seven relocations directly from C with the original 24-byte frame. Removed all 25 guards from [Note 2010](2010-game-color-effect-initializer-guarded-match-20261102.md).

Direct pool indexing and chained start/current RGB assignments recover the compiler's argument load order. With five records already present the routine returns -1 without touching the stacked startBlue argument. Successful requests preserve the blend and padding, clear the 12-byte state block and return the previous index.

[Regression](../../scripts/verify-color-effect-initializer.py) verifies US ROM and linked slots for the initializer, three callers, bzero and memcpy. It checks the raw owner against the fitted object and runs 11,256 guest cases over three layouts with modeled and actual bzero. Three sparse full-pool tests omit the startBlue byte. All 120 caller scenarios passed with factory outcomes modeled. Negative indices are mapped guest probes only. Each native profile (-O0, -O2, -O3) checked 2,048 cases across all 288 backing bytes and rejected three controls.

Against 61356d959 the five other raw functions retained bytes and relocations. Independent linking and production preserved all 1,475 fitted objects, ELF with 20,292 symbols, map, binary and progress CSV. Verified 811 native symbols and seven effect definitions. All 5,919 linked functions match with zero drift and 132 assembly entries remain. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
