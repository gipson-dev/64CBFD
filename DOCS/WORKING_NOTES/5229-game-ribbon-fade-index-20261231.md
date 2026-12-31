# Particle ribbon fade index ? 2026-12-31

[drawParticleRingRibbon](../../conker/src/game/generated_E1280.c#L277)
(func_150B4710) now uses previous to walk backward through the fade
samples. The fade loop initializes it from the head. Drawing initializes
it again before use, even when the backward pass is disabled. Forward
and backward factors remain separate. Overlapping fades still apply the
backward pass last.

Compared with [Note 5216](5216-game-ribbon-depth-20261231.md),
IDO now emits 390 of 596 words directly. Only the save and restore of
a3 at words 521 and 526 changed. Both use the retail stack offset 156
instead of 152. All 206 remaining guard entries are unchanged.

## Verification

- The 288-byte frame, 13 relocation sites, nine neighbors and data
  sections are intact. The fitted object matches the baseline.
- The [ribbon tests](../../tools/tests/test_game_ribbon_150b4710_study.py)
  require the retail spill pair without disassembly adjustments. All
  three tests passed, including 256 guest comparisons and native edge
  checks with a deliberate phase mutation. The [fade check](../../scripts/verify-ribbon-fades.py)
  compared 28,400 cases per optimization level at -O0, -O2 and -O3.
  These checks use modeled helpers. No live rendering or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,991 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,635 modifying
guards and 2,704 checks. No assembly classification changed.
