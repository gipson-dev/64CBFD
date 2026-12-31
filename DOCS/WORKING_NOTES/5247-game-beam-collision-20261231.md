# Bone beam collision - 2026-12-31

[updateBoneBeamAndImpact](../../conker/src/game/generated_12DAB0.c#L559)
is the new native alias for func_15101378. The collision result holds
only zero or one. An unsigned byte recovers the unsigned reload and an
explicit block boundary joins the two paths before the mode check.
Words 160, 180, 183, 184 and 188 now match directly. Words 181, 185
and 186 still need guards for the register choice and unsigned copy.
IDO emits 357 of 403 words directly, up from 352.

## Verification

- The 240-byte frame, six relocations, 22 neighboring definitions, data,
  read-only data and alternate float definition were preserved. Only
  eight words in the compact function changed. The fitted object matched.
- [Beam test](../../tools/tests/test_game_beam_anchor.py) ran 14 ticks
  each on the bound raw IDO code and the linked retail slot. Eight cached
  aim cases, four collision hits or misses, suppression and a stale tag
  covered both paths with modeled helpers.
- A private SDK32 UBSan harness checked the exported alias and ran 256
  cases each at -O0 and -O2. Each integer distance from 2 through 129
  was tested as a hit and a miss. Checks included hit visibility, distance
  writes, helper call count and the 20-unit setback above 40 units.
  No hardware or gameplay test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,840 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,484 modifying
guards and 2,704 checks. No assembly classification changed.
