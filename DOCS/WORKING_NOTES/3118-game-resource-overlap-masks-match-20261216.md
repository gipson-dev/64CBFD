# Game resource overlap masks · 2026-12-16

[`func_15017B20`](../../conker/src/game_44C40.c) matches the full US retail slot at `0x15017B20..0x15017FA4` (end exclusive). The 289-word routine replaces a three-word placeholder. The old slot differed in 288 words. No new word patches or build options were required.

## Recovered behavior

The only direct Game caller is [`func_15017930`](3117-game-resource-record-selection-match-20261216.md). At `0x1501797C` it passes the base of the 52-byte records and a count computed from the unsigned byte length. The callee treats the count as signed for its loop conditions. The caller still matches all 124 words.

1. Allocate 40 bytes per record, call `func_150A0D14` to update the angle fields, then pass the input and the new bounds entry to `func_15017FA4`. That second helper remains a stub in the current C build.
2. Clear two 24-byte masks. Option bit `0x04` excludes a record from both. A low flag pair of 3 or option bit `0x08` selects the first mask. Other eligible records enter the second.
3. Reset every overlap count. For each member of the second group, clear its three 64-bit words, then compare it with every member of that group, including itself. When the signed 16-bit intervals overlap on all three axes, set the corresponding bit and increment the count.

For intervals `[a,b]` and `[c,d]`, retail accepts `a <= c < b`, `c < a < d` or `a < d < b`. This matters for zero-width and reversed intervals. The C preserves those comparisons and advances each word pointer when its unsigned bit rolls over. Taking the address of the enclosing bounds entry for the output cursor reproduces the compiler's separate argument and cursor calculations.

The masks hold 192 records. The routine assumes valid input sizes and successful allocation for nonempty input. No extra capacity check or failure path was added.

## Verification

- The object and an independently assembled reference agreed at all five link placements, including the signed low-half boundary. The 104-byte frame, 22 relocations, all 289 words and the five neighboring functions verified. The four 64-bit shifts compile to calls to `__ll_lshift`.
- All 28 cases passed on the retail instruction interpreter and native 32-bit C at `-O0` and `-O2`. Inputs covered both masks, exclusion precedence, each axis, identical and touching endpoints, signed extremes, and counts around 64, 128 and 192. External calls were simulated. Twenty deliberate source changes were detected.
- The interpreter executed 288 of 289 instructions. The outer loop skips nonpositive counts at word 117. The branch-likely at word 144 tests the same saved count for nonpositivity, so the processor annuls word 145 on all reachable paths. The binary comparison includes that word.
- The isolated and installed suites each passed 201 tests. The prior caller fixture now uses the recovered void return type and signed count. Both tool checks passed, with 11,387 unchanged helper and fixture fingerprints verified.
- Production Make rebuilt only this owner. All 1,454 other objects and 189,088 protected data bytes stayed identical. The predicted, reference and production ELFs agree without exclusions. Of 955 changed bytes, 867 belong to this routine. The remaining 88 comprise 41 symbol-table and 47 string-table bytes. Five symbols changed table position without changing address. All seven image mutations were rejected.

Production ELF SHA-256 is `c2c44371398ab41662709fe2e4bc634681965017dcc2d73e9a78243974b57d19`. The pre-install archive SHA-256 is `af2d8dbdba096133474c91eb4ed602ca7324deee8c82788bf8b6c43d6870a9e5`.

## Next step

The recount is **5,082 / 5,527 (91.95%)** overall and **4,409 / 4,854 (90.83%)** in Game. Init and Debugger remain exact across their converted functions. Zero address drift, 445 still different, **169 more** to reach 95%.

Recover the 267-word bounds helper `func_15017FA4` next. The call at `0x15017BA0` now has a verified caller. The sampled host output contains empty bodies for all five inspected symbols. Active host build provenance remains unverified. No host files, Release artifacts or saves changed. This work establishes binary matching and simulated behavior only.
