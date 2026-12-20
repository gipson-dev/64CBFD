# Actor dimensions with retail switch tables - 2026-12-20

The [earlier switch study](3360-game-actor-dimension-switch-audit-20261219.md) needed separate dispatch tables for its 291-word body. Tools `db334a6e` now produces a 317-word body and a 160-byte frame for `func_1507C3E0`. All 122 linked table words agree with the original 488 bytes at `0x8009B4A0`. The private candidate reads those tables in place.

| Destination | Earlier switch | Current and retail |
| --- | ---: | ---: |
| State group | 89 | 101 |
| 0x25 and 0x2E | 175 | 189 |
| 0x36 | 181 | 196 |
| 0x9A | 187 | 203 |
| 0xAC | 194 | 210 |
| 0x89 and 0xBA | 201 | 217 |
| 0x53 | 208 | 224 |
| Default | 224 | 241 |

Indices count words from the function entry. The trial uses a volatile scratch array and a volatile first output pointer to explore storage lifetimes. These are experimental compiler controls. The intended stack values are zero at offset 0x64, base radius at 0x98 and height at 0x9C. The draft still lacks the retail ra and f20 saves and the full set of output pointer spills. Only 68 of 317 body words match after relocation, leaving 249 differences. Three trailing padding words are outside that measurement.

## Reproduction

From the repository root under WSL run `python3 -B -m unittest -v tools.tests.test_game_dimension_switch_1507c3e0_study.DimensionLayout.test_retail_switch_tables`. Then run `python -B -m unittest -v tools.tests.test_game_dimension_switch_1507c3e0_study.DimensionLayout.test_z_guest_outputs` with Unicorn on the Python path. The latter test skips when Unicorn is missing. Both checks ran successfully here using WSL for IDO and Windows for Unicorn.

The guest test ran all 256 IDs under 32 configurations and reproduced 106 distinct triples across 8,192 cases with no differences. Separate native checks using the Note 3360 harness at O0 and O2 matched all 49,152 expected bytes at each level. Three altered switch labels and a changed attachment threshold each failed the comparison.

Next investigate how to keep expanded radius in f20 while retaining the table positions. Verify the calling convention, full owner, padding and image before adoption. Production source, tables and counts are unchanged.
