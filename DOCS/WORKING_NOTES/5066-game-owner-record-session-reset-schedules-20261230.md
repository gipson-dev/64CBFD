# Game owner record and session reset schedules

| Routine | Direct words | Guards |
| --- | ---: | ---: |
| [createOwnerTrailRecord](../../conker/src/game/generated_1DD500.c#L241) | 107 to 110 of 115 | 8 to 5 |
| [resetGameSessionState](../../conker/src/game_3BA70.c#L25) | 60 to 65 of 83 | 23 to 18 |

IDO folds a jump before clearing the owner record fields. The remaining five words permute existing instructions without changing the six relocation sites. The paired compiler profile still supplies only func_151B03B8.

The session reset jump falls between the first and second stores to D_800D9950. All five words at indices 63 through 67 now match. The last five guards still adjust the base register for D_800D9AA0. Neither scheduling change affects the separately recompiled PC code.

## Verification

- [Owner record](../../scripts/verify-owner-record.py) checked 38 paths, 928 cases per guest stream, 104 cases per tested caller and 12 native runs. Caller tests cover specific call windows. They do not qualify the full func_15194794 parent.
- [Session reset](../../scripts/verify-session-reset.py) checked all 18 remaining word and relocation pairs, 24 guest cases, 882 access prefixes and the original caller. Three native optimization levels passed and rejected the shortened loop.
- Both privately assembled objects and the independent ELF matched the baseline. Production Make retained all 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions matched with zero drift.
- US ROM verification compared 67,108,864 bytes. SHA-1 remained 4cbadd3c4e0729dec46af64ad018050eada4f47a.
