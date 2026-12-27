# Tagged effect overlap scanner drops 57 guards

[hasTaggedEffectOverlap](../../conker/src/game/generated_17CAF0.c#L2798) (func_151555AC) now needs 24 of its original 81 guards. It remains the only guarded function in this owner. The linked 96-word result is unchanged. There is no additional compiler-only credit.

The two column indices are copied once as an array member. Each 0x1A0-byte row contains 104 pointer slots. A typed node prefix exposes the next link, center, extent and tag. The descending index search preserves the nonpositive count case and inclusive rectangle comparisons. The existing [caller](../../conker/src/game/generated_17CAF0.c#L2773) still supplies four arguments.

## Remaining differences

The 72-byte frame and column home at sp+60 match. Word indices 7 through 23 cover the table copy, address setup and first column lookup. The compiler uses D_800DCE50 + 0x340 where retail binds D_800DD190. The verifier checks this identity in the linked ELF. Indices 35, 36 and 46 use a different temporary for the loaded tag. Indices 84, 85, 87 and 89 cover the column increment and outer branch. No instructions are inserted or deleted.

A private address cast separated the snapshot destination from the column lookup base and reduced the raw word differences to 16, but grew the frame to 80 bytes and sent the pointer through a 32-bit integer. Retain the typed form while investigating separate address generation. See [Note 1998](1998-effect-overlap-scanner-guarded-match-20261102.md) for the previous baseline.

## Verification

Run `python3 -B scripts/verify-effect-overlap.py` from the repository root after linking. It checks the exact 24 differences against the guard manifest, six raw and six fitted relocations, the installed bytes and the single direct call site at ROM 0x182974. Raw and fitted code each passed 323 guest cases with 95 of 96 words executed. The native boundary grid passed at -O0, -O2 and -O3 with UBSan. Four controls per profile independently detected omitted rows, omitted columns, an exclusive boundary and an incorrect tag index. Live gameplay was not tested.

The private 41-function object and all 1,475 production object hashes matched the prior build. ELF, map, extracted binary and progress CSV stayed identical. The entire 67,108,864-byte US ROM matched by comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,362 guard rows cover 1,037 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The retention audit still accounts for 132 assembly slots.
