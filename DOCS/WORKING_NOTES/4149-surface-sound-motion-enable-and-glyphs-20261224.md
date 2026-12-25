# Surface sounds, motion, enable modes and fixed-width text

The unguarded count advanced to 4,427 of 5,919 (74.79%). The remaining 95,413 guard rows cover 1,492 C functions. At this denominator 13 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_10011EB8 | 57 | 6 | 2 | selectSurfaceSound |
| func_1511AF30 | 83 | 9 | 8 | updateCommandWithRestingOffset |
| func_1514E920 | 47 | 1 | 19 | applyOwnerEnableMode |
| func_150413FC | 33 | 2 | 9 | appendFixedWidthGlyphs |

The Init lookup uses its incoming surface argument for the mapped bank. The two calls in game_981E0.c use either a null volume pointer or a writable halfword. A five-entry row holds sound and variant-count pairs. The three-argument definition supersedes a stale commented draft. One zero alignment word follows the compiler body.

The callback at 0x80088F00 reuses a delta across mutually exclusive command and resting paths. The mode handler at 0x8008AB68, also called by func_1514E9DC, follows the owner extension to its attachment only when disabling. Other modes retain the fallback return and context. The text loop reuses the display-list pointer returned by func_15041508 and keeps unsigned eight-unit cursor arithmetic.

Run python3 -B scripts/verify-surface-sound-motion-enable-and-glyphs.py for the raw compiler comparison and 94 cases per guest image. Run python3 -B scripts/verify-native-surface-sound-motion-enable-and-glyphs.py for the same cases at O0, O2 and O3. Modeled helpers check sound bank selection, volume stores, the one-unit approach threshold, random sample gating, null attachments, fallback dispatch, glyph order and cursor wrap. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
