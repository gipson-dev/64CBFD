# Game and Init scheduling candidates

At 34581680f, twelve private source variants remove 24 differences in
the selected raw compiler profiles. None is guard-free. No production
source, ledger or progress change is included here.

## Reproduction

In each named source function replace the line break and indentation
**after** each listed original line with a single space. Apply the
changes together using line numbers from the baseline. The source token
sequence must stay identical. Use the original function name and Make
compiler profile. Compare against the fitted function including relocation
bindings. Offsets are hexadecimal bytes relative to function entry.

| Function | Source | Join after lines | Differences before / after | Recovered offsets |
| --- | --- | --- | ---: | --- |
| func_15169070 | [game_1944C0.c](../../conker/src/game_1944C0.c#L1034) | 1034, 1035 | 20 / 16 | 0x8c, 0x90, 0x94, 0x98 |
| func_151674F8 | [game_1944C0.c](../../conker/src/game_1944C0.c#L289) | 289, 290 | 91 / 87 | 0xac, 0xb0, 0xb4, 0xb8 |
| func_15084D70 | [generated_B21B0.c](../../conker/src/game/generated_B21B0.c#L136) | 136, 137, 138, 139 | 16 / 13 | 0x374, 0x378, 0x380 |
| func_1518BD60 | [generated_1B8F40.c](../../conker/src/game/generated_1B8F40.c#L182) | 182, 183, 184, 185 | 58 / 55 | 0x54, 0x58, 0x60 |
| func_1502E4C4 | [generated_58F80.c](../../conker/src/game/generated_58F80.c#L1347) | 1347 | 25 / 23 | 0x27c, 0x288 |
| func_151739B0 | [generated_1A0E60.c](../../conker/src/game/generated_1A0E60.c#L95) | 95, 97 | 70 / 68 | 0x220, 0x240 |
| func_150FA520 | [generated_126F60.c](../../conker/src/game/generated_126F60.c#L503) | 503 | 30 / 29 | 0xec |
| func_15193660 | [generated_1C0B10.c](../../conker/src/game/generated_1C0B10.c#L54) | 54 | 9 / 8 | 0xac |
| func_15062E24 | [game_83300.c](../../conker/src/game_83300.c#L4609) | 4609 | 14 / 13 | 0x70 |
| func_151019C4 | [generated_12DAB0.c](../../conker/src/game/generated_12DAB0.c#L809) | 809 | 31 / 30 | 0x3b0 |
| func_10001194 | [init_1050.c](../../conker/src/init_1050.c#L72) | 72 | 75 / 74 | 0x1b0 |
| func_151E24F0 | [generated_20AE20.c](../../conker/src/game/generated_20AE20.c#L1704) | 1704 | 96 / 95 | 0xc0 |

The two largest reductions are in game_1944C0.c. Both keep descriptor
setup, column initialization and the do-loop header together.
The combined private build used the Make compiler, padder and assembler
with both source edits and exactly the eight listed rows removed.
The fitted object and the production object shared SHA-256
`9175dc49f783db602570293af2d6015431bee69b45f55330671676684b65d5ed`.
Caller review, guest and native behavior, full-image and production
checks remain before adoption.

## Controls and exclusions

- Tested the candidates individually. Symbol layouts and neighboring
  bytes and relocations stayed fixed in the tested profile. Each original
  difference set matched its ledger offsets. No new offset was required.
- Dropped func_15003570 because its word-only improvement disappeared
  with relocation comparison. Another 828 ordering variants did not
  reduce the 14 differences.
- Excluded func_150825C0 and func_151B42A4 because the baseline comparison
  found 29 and 48 differences against 21 and 44 ledger entries respectively.
  Resolve those mismatches before relying on a candidate score.
- The private bank conker/build/asm-5403-private contains exact53.json,
  min53.json and the reduced source trials. This is a compiler screen,
  with no gameplay or ROM reproduction claim.
