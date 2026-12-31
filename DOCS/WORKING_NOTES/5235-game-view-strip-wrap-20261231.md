# View-facing trail strip wrap check - 2026-12-31

[drawViewFacingTrailStrip](../../conker/src/game/generated_1C2C60.c#L2682)
(func_1519B4B8) tests the signed loop index explicitly after decrementing
it. A negative index still wraps to the final history entry. IDO now
matches words 559?561 and 584?585 directly. The position copy needs
new guards at words 565, 567, 572 and 576. The net gain is one direct
word, bringing the total to 359 of 601 with 242 guards.

## Verification

- All three compiler profiles preserved the other 68 functions and
  data sections. The raw owner manifest changes only the renderer and
  aggregate text hashes. All 22 bindings and the fitted object match.
- The [view strip study](../../tools/tests/test_game_view_strip_1519b4b8_study.py)
  checks the new raw digest, direct spans and each new guarded instruction.
  Path comparisons, mutation controls and 288 guest cases passed with
  modeled helpers. No gameplay or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,944 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,588 modifying
guards and 2,704 checks. No assembly classification changed.
