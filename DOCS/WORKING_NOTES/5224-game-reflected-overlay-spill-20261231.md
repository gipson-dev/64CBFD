# Reflected viewport overlay spill ? 2026-12-31

[emitReflectedTextureRectangles](../../conker/src/game/generated_1AC2F0.c#L336)
(func_1517FB9C) now computes the first horizontal subpixel correction
before the right and bottom edges. The expressions and SDK arguments
are unchanged. IDO places the store at word 255 and the load at word
435 directly at stack offset 0x50. These were the only accesses to
the old 0x4C slot. Eleven guards remain across five spill slots.

## Verification

- Only those two raw words changed. The 633-word function retained its
  216-byte frame and four relocations. The other 27 functions and data
  sections were unchanged. The fitted object matches the baseline.
- The [overlay regression](../../tools/tests/test_game_overlay_1517fb9c.py)
  checks the direct spill pair and derives the remaining ledger entries.
  It verifies four retail call sites and compares 1,024 cases against
  retail execution and an independent rectangle model. Native runs at
  -O0 and -O2 matched all 96 output bytes per case. Reversing a texture
  derivative was detected. These tests cover display-list output.
  No live gameplay test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,502 guard-free functions and 744 guarded functions,
with 59,018 modifying guards and 2,673 checks. The project has 5,128
guard-free functions and 791 guarded functions, with 65,662 modifying
guards and 2,704 checks. No assembly classification changed.
