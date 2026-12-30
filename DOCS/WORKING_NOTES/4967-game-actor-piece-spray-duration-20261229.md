# Game actor piece spray duration

[emitActorPiecesAndSpray](../../conker/src/game/generated_1FA770.c#L625) sets both surface duration fields to 120 in one assignment. IDO exchanges t7 and t8 at words 306, 307, 320 and 321. The two halfword stores still target frame offsets 0xEC and 0xEE in that order. Words 306 and 320 now match directly.

The [verifier](../../scripts/verify-actor-piece-spray.py) checks 374 words and 40 relocation sites. The raw object matches 238 positions including bindings. Once the ten packed literals are bound to their retail addresses, 258 instruction words match. The remaining 136 guards cover 116 register differences and 20 literal relocations. Both calls at 0x1507D88C and 0x150289B0 now match the ROM, updating the earlier observation in [Note 3045](3045-game-actor-piece-spray-match-20261214.md).

## Checks

- The private test harness accounted for the four changed register fields before applying the existing register comparison. It passed 15 GNU links across five layouts, 374 instruction mutations and 40 binding mutations.
- Guest checks ran 112 profiles across three streams with 48 caller profiles and 1,701 interrupted runs. The SDK32 fixture ran 54 vectors at O0, O2 and O3 and rejected 36 negative runs. Providers were modeled.
- IDO reported six existing pointer/integer warnings before and after the change. All 51 other owner functions and all 1,475 production objects stayed byte-identical. The independent and production ELF files matched. The 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
