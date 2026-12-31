# Quad and strip scheduling - 2026-12-31

[drawViewDependentQuad](../../conker/src/game_169510.c#L659)
(func_1513DB00) isolates the optional texture bind so IDO reloads the
display-list cursor from its argument slot at word 223. Direct matches
rose from 254 to 255 of 295 words. The 144-byte frame, 20 relocation
sites and 58 neighboring definitions stayed intact. A shorter source
variant changed func_1513FAB4 by 32 bytes and was discarded.

[drawType46Strip](../../conker/src/game/generated_F2820.c#L148)
(func_150C56A4) declares width before the eye pointer. The eye pointer
spill now uses stack offset 0xA0 and its reload at word 129 matches.
The store still needs register correction. Direct matches rose from
131 to 132 of 313 words. The 176-byte frame, 27 relocation sites and
14 neighboring definitions stayed intact.

## Verification

- Both fitted objects were byte-identical. Data and read-only sections
  were also checked before fitting.
- [Quad tests](../../tools/tests/test_game_quad_dispatcher.py) ran 112
  cases on both raw and retail MIPS and 96 native combinations at -O2.
- [Strip tests](../../tools/tests/test_game_type46_strip.py) ran 512 cases
  each on raw and linked MIPS against the single-precision model.
  There was no native strip or hardware run.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,752 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,396 modifying
guards and 2,704 checks. No assembly classification changed.
