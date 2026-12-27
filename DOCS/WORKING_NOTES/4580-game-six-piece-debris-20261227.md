# Game six-piece debris scheduling

[emitSixPieceDebris](../../conker/src/game/generated_19E040.c#L77) (func_15170B90) loads D_800A6F94 after the three packet coefficients and before the first helper call. This recovers 14 more instruction or relocation positions in the original 205-word slot. The frame remains 288 bytes.

The old ledger checked every position. Only 47 rows actually changed a word or binding. The new ledger patches 33 positions. The other 158 previously identical rows move from individual build-time checks to a separate regression test that fingerprints all 205 raw words and 21 relocation sites. This is still a guarded match.

## Verification

- Run `python3 -B scripts/verify-six-piece-debris.py` after building. It compares every remaining patch and binding with the compiler and fitted object, checks the linked slot against retail and uses the current packet declarations for native tests.
- All 1,440 guest cases passed across raw, fitted and original code, including full 96-byte packets. The 844 fault prefix pairs compare the fitted and original streams only. Native SDK32 passed 1,024 cases each at -O0 and -O2 with seeded reserved bytes. All 11 negative controls failed as expected. This does not establish hardware fault order for raw C.
- The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,343 guard rows remain across 941 Game, 56 Init and one Debugger function.

A separate private trial on func_1519D454 reduced its 14 differences to two but disturbed 81 expected words in func_1519D9F4. The attachment owner and its guards are unchanged.
