# Oriented strip caller execution - 2026-12-20

Tools `b91c10a7` runs the original caller instructions with both retail and the [private candidate](3470-game-strip-owner-context-20261220.md) at `func_1513FAB4`. The privately repaired wrappers each match 17 retail words after binding their single call at byte 44. They already had matching production bytes and receive no additional credit.

| Caller | Behavior | Runs across both bodies |
| --- | --- | ---: |
| `func_1513FA2C` | Unit scale, ordinary order | 18 |
| `func_1513FA70` | Unit scale, alternate order | 18 |
| `func_151B863C` | Forwards the signed view through `func_1513FA70` | 18 |
| `func_151BE4B8` | Derived scale, disabled, mismatched tag and empty record paths | 72 |

Each body exercised 83 of the 85 caller words. Indices 19 and 25 in the conditional caller duplicate loads at 14 and 22 and were never reached. Views 0, 3 and -1 arrive with deliberately nonzero upper bits. Checks cover allocation failure, fresh and reused buffers, scale values, argument order, call traces, returned pointers, public memory, saved registers and stack restoration.

Run `python3 -B -m unittest -v tools.tests.test_game_oriented_strip_1513fab4_study` from the root in WSL. All six tests passed. Cleanup at `0x1516972C` is modeled at the call boundary. The suite does not execute the renderer table dispatcher or prove arbitrary stack aliasing.

The strip remains private at 121/336 words. Recover the missing cursor updates and remaining instruction differences before padding and full-image qualification.
