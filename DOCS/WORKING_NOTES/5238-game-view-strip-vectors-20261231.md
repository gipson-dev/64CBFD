# View-facing trail strip vectors - 2026-12-31

[drawViewFacingTrailStrip](../../conker/src/game/generated_1C2C60.c#L2682)
(func_1519B4B8) computes the three direction components together
after reading eye X. Eye Y and Z still follow in order. Each subtraction
keeps its original operands and the cross product is unchanged.

Relative to [Note 5235](5235-game-view-strip-wrap-20261231.md), IDO
now matches words 243, 245, 249, 382, 384 and 388 directly. No new
guards are needed. The direct count rises from 359 to 365 of 601
words, leaving 236 guards.

## Verification

- All three compiler profiles preserved the other 68 functions and
  data sections. The raw owner manifest changes only the renderer and
  aggregate text hashes. All 22 bindings and the fitted object match.
- The [view strip study](../../tools/tests/test_game_view_strip_1519b4b8_study.py)
  checks the new raw digest, direct spans and all six newly direct words.
  Path comparisons, mutation controls and 288 guest cases passed with
  modeled helpers. No gameplay or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,926 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,570 modifying
guards and 2,704 checks. No assembly classification changed.
