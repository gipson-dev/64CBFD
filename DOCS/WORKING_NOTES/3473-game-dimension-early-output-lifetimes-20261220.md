# Actor dimension output lifetimes - 2026-12-20

Tools `72a1cdd0` improves the [switch study](3472-game-actor-dimension-retail-tables-20261220.md) for `func_1507C3E0` from 68 to 89 matching body words. The initial case computes radius first. Four other early exits keep height in a scalar through the base-radius assignment. The experimental pointer qualifier moves from the height output to the base-radius output.

The complete source file still produces 317 body words and a 160-byte frame. The table comparison verified all 122 entries and all 12 code relocation sites. The Windows Unicorn test passed all 8,192 cases. The 32-bit native harness matched the 49,152 reference bytes at both O0 and O2. Changing any of the three tested case labels or the attachment threshold broke the comparison.

Keeping height in a scalar through the attachment adjustment gave a separate 313-word trial with 107 matching positions. It reached the retail publish block at word 289 but ended four words early. The final output pointer reloads and ra/f20 restoration still need investigation. Do not conflate the shorter trial with the committed candidate.

The current study has 228 differing body words. The early return paths now spill a1 and a2 but the prologue still lacks the a3 spill and the ra/f20 saves. The volatile storage is a layout experiment. No production change or matching credit.
