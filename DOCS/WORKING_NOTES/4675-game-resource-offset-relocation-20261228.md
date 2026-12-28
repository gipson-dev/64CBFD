# Game resource offset relocation - 2026-12-28

[relocateResourceOffsets](../../conker/src/game_57FA0.c#L225) (func_1502B4A8) now emits all 72 words directly, with no frame or relocations. This removes the 17 guards from [Note 992](992-game-offset-relocator-typed-scan-and-guarded-bulk-match-20261005.md).

The bulk loop uses the same offset and length fields as the count scan. This gives IDO the retail register allocation in the two-entry loop. The zero-count scan includes the entry whose length has bit 31 set. The loop then masks the length to 28 bits, clears absent offsets and adds the table base with unsigned wraparound for populated entries.

## Verification

- The [tools test](https://github.com/gipson-dev/64CBFD-Tools/blob/099ea23744f306787fb757819b18fd6bd4f61384/tests/test_game_offset_relocator_match.py) now compiles the current source and retains the old guarded fixture as a control. All six tests passed. The 4,665 fixed and scanned cases covered all 71 reachable instructions. Another 448 mixed tables exercised per-entry lengths and wrapping offsets.
- [The owner verifier](../../scripts/verify-resource-offset-relocation.py) checks fresh Make-profile IDO output, the fitted object, the linked US slot and the complete caller func_1502B6BC, including the direct call at ROM offset 0x58C48.
- The SDK32 word-buffer harness uses -fno-strict-aliasing and UBSan traps. It passed 2,773 cases per profile at -O0, -O2 and -O3 and rejected four mutations. No hardware or gameplay test ran.
- Private trials for func_151B9690 and func_151C5280 changed other stack locations or the frame. Both keep their two guards.
- The independently predicted object and ELF were identical to production. All 1,475 object hashes, 20,292 ELF symbols, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift and the inventory retained 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
