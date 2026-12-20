# Note 3449 - Type-32 actor bursts

## Behavior and caller

The assembly caller func_1507D754 passes the actor at 0x1507DABC and ignores v0. Retail reads the type byte before testing the pointer, so callers must supply a valid actor. A type other than 32 returns 1. The active path falls through without a defined C return value, consistent with the neighboring factory routine.

For active type-32 actors, the first pass requests six to nine effects and stops on the first failed allocation. A second pass issues two to five calls to func_151DA6F8. Two random bits determine the final zero to two effects. The alternate CBFD-Recompiled draft supplied the starting structure. Retail loads established the signed halfword width, byte type and floating-point position and rotation fields.

## Validation

All 461 words match directly from IDO C with a 448-byte frame and no new word guards. The slot spans ROM 0xE9938 through 0xEA06B. The neighboring text and relocations are unchanged.

MIPS traces agreed for 1,024 modeled inputs. Native checks at -O0 and -O2 passed 1,024 cases each. Tools commit 13d42cfc checks the linked call site, actor gates, allocation failure and burst counts. All 63 selected tests passed after linking. Gameplay rendering was not tested.

The independent comparison accounted for 17 reordered symbol records. The predicted, isolated Make and production ELF share SHA-256 `171aa91a7270c37852e6dc5949991d34d150f0749a6b14610de5f065c6bae6d3`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged.

Total 5,401 / 5,513 (97.97%). Game 4,728 / 4,840 (97.69%). All 112 remaining differences are in Game.
