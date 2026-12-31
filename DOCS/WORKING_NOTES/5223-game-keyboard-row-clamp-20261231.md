# Cheat keyboard row clamp ? 2026-12-31

[updateAndDrawCheatKeyboard](../../conker/src/game/generated_215960.c#L2108)
(func_151EE184) now sets the local changed flag after clamping the
column on downward movement into row four. IDO emits the address and
flag in retail order and uses ordinary branches with empty delay slots.
This removes six guards at word indices 40?43 and 46?47, leaving 17.

## Verification

- The raw function retains 665 words, a 208-byte frame and 107 relocations.
  Only the six listed words changed. The other 26 functions and the data
  sections stayed intact. The fitted object matches the baseline.
- The [keyboard regression](../../tools/tests/test_game_keyboard_151ee184.py)
  checks both branch encodings and delay slots before applying the remaining
  guards. It verifies the caller and retail bytes, compares 512 guest cases
  and 512 native cases each at -O0 and -O2, and detects a deliberately
  altered input condition. These runs use simulated dependencies.
  No live gameplay test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,502 guard-free functions and 744 guarded functions,
with 59,020 modifying guards and 2,673 checks. The project has 5,128
guard-free functions and 791 guarded functions, with 65,664 modifying
guards and 2,704 checks. No assembly classification changed.
