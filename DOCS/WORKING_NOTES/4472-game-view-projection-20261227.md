# Per-view projection fields recover two compiler-only matches

The 0x180-byte ViewProjection138520 record now names the unsigned normalization halfword at 0xB8 and two fixed projection matrices at 0x100 and 0x140. The adjacent perspective builder writes those offsets. Both readers use the live page selector for each lookup.

| Function | Name | Words | Relocations | Guards removed |
| --- | --- | ---: | ---: | ---: |
| [func_1510B690](../../conker/src/game/generated_138520.c#L159) | refreshViewMatrixProducts | 73 | 18 | 20 |
| [func_1510B7B4](../../conker/src/game/generated_138520.c#L174) | appendViewportCommands | 105 | 8 | 24 |

The matrix pass reads both fixed matrices, updates the product and refreshes the frustum for each view. Its two direct calls are at 0x15019170 and 0x15019260. The viewport helper writes twelve packets and advances the command pointer by 96 bytes. Its direct calls are at 0x15019658, 0x1510BA78, 0x1517AB94, 0x15185430 and 0x15187184. The field accesses let IDO choose the retail base, shift and page-load order. Both signatures are unchanged.

## Verification

Run these checks from the repository root with the linked US build and tools at b9c23e4e.

- `python3 -B scripts/verify-view-matrix-pass.py` recompiles both functions, checks the raw words and relocations against the installed object, verifies the Game text against retail and exercises the matrix pass. All 73 instructions were reached across 840 guest cases. The 120 native cases passed at -O0 and -O2.
- `python3 -B -m unittest -v tools.tests.test_game_viewport_command_helper` passed all 12 tests. The native fixture checks the record size and field offsets. It ran 65,600 cases including every unsigned halfword. The guest model checked 97 paired cases and three invalid input prefixes, reaching all 105 words. Invalid page and wrapping index cases are guest-only. Gameplay and pixel output were not tested.

The complete private 14-function object and all 1,475 production object hashes matched the previous build. ELF, map, extracted binary and progress CSV stayed identical. The entire 67,108,864-byte US ROM matched by comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,198 guard rows cover 1,027 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The retention audit still accounts for 132 assembly slots.
