# Local variable lifetimes in effect and ray routines - 2026-12-22

This revisits Notes 3806 and 3807. The three functions were already converted. Their C statements still run in the same order.

| Function | IDO words | Relocations | Previous guards | Remaining guards |
| --- | ---: | ---: | ---: | ---: |
| func_15081C20 | 123 | 4 | 12 | 0 |
| func_151DC260 | 137 | 12 | 10 | 0 |
| func_151DC484 | 134 | 12 | 17 | 1 |

For the ray intersection, compute the center before declaring the scaled vectors. End their scope after restoring the hit heights, then declare the distance vector in its own block. This recovers the conversion delay and both instruction schedules.

In each effect preset, declare the burst only after submitting the trail. Both burst setup sequences now match directly. The last guard keeps the alignment NOP inside the original 540-byte symbol extent of func_151DC484. All 394 executable words and all 28 bindings match before padding.

The ledger has 93,519 rows across 1,732 functions. Of 5,759 converted functions, 4,027 have no guard entry. The converted count, linked match count and 292 remaining assembly slots are unchanged.

The raw and padded code passed 270 ray cases using retail math helpers and 96 request comparisons per preset. Native SDK32 checks covered 4,177 ray and actor cases and 131,072 preset cases per optimization level at -O0 and -O2. Six mutation controls failed as expected at both levels.

Scoped Make rebuilt both changed owners with Makefile and ledger timestamps ignored. All 1,475 object hashes, ELF, map, 189,088 protected data bytes and four progress files remained identical. All 5,759 converted functions matched with zero drift. The 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
