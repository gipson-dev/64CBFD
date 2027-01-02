# Scene node lighting stack trace - 2027-01-02

The existing scene-node renderer test excluded the stack when comparing
public memory. The [additional check](../../scripts/verify-scene-node-spill.py)
compares all recorded accesses made by func_150311C4 itself, translating
only the raw light-buffer address at SP+0x88 to the retail SP+0x50.
It rejects partial accesses and accesses to the other slot. The mocked
helpers are outside this trace.

| Path | Cases | Expected accesses |
| --- | ---: | --- |
| Lighting bypassed or early return | 98 | None |
| Buffer already cached | 32 | Store pointer, read twice |
| Allocation failed | 32 | Store null twice, read null |
| Allocation succeeded | 32 | Store null, store pointer, read twice |

All 194 cases matched. Replacing any single raw access with its retail
counterpart broke the check. Keep the two stores and three loads together.
The existing native test had omitted NODE_LIST_BIT when extracting the
renderer from its translation unit. Tools commit 355adf2c includes the
production conditional macro so GCC handles indices 32 and above.
All five tests passed, including SDK32 at -O0 and -O2.

Run from the repository root in the verification environment.

```sh
python3 -B scripts/verify-scene-node-spill.py
python3 -B -m unittest tools.tests.test_game_scene_node_renderer
```

Private compiler screens covered 379 lookup and storage forms, 36 block
placements and 360 conditional expressions. These include diagnostic
forms with changed semantics. No trial improved the five differences.
The direct lookup without a named buffer shortened the function to 472
words. Moving the block after packet emission changed branch order.
Future trials must preserve the 474 words, 280-byte frame and 41 bindings.
Production C, guards and matching credit are unchanged.
