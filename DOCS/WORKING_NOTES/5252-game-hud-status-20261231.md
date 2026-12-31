# HUD distance and right icon scheduling - 2026-12-31

[drawHudStatus](../../conker/src/game/generated_215960.c#L149)
(func_151E89A0) now separates the nearby flag update from the squared
distance test and computes the right icon's adjusted row before the draw
call. Both explicit block boundaries compile without extra branches.
Seven additional words match directly and word 761 now differs, bringing
the direct match from 697 to 703 of 819 words. The remaining 116 guards
include the distance constant binding, digit and icon schedules.

## Verification

- The 344-byte frame, 78 relocation sites, 26 neighboring definitions,
  data and read-only data were checked. The fitted object stayed identical.
- [HUD status tests](../../tools/tests/test_game_hud_status_151e89a0.py)
  verified the caller, 6,250,000.0 distance constant, instruction
  permutations, ledger, linked slot and retail image. The new right icon
  sequence computes the bottom edge from the adjusted row directly.
- Raw and retail MIPS traces agreed across 2,048 cases. Native builds
  at -O0 and -O2 each reproduced the 4,417,684-byte trace from the first
  1,024 cases. Helpers were modeled. No live rendering or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,764 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,408 modifying
guards and 2,704 checks. No assembly classification changed.
