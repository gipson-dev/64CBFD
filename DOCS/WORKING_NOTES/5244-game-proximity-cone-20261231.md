# Proximity cone selection - 2026-12-31

[selectNearestActorInCone](../../conker/src/game_A28B0.c#L530)
(func_150768DC) now explicitly continues the scan after testing a nearer
candidate. This ends the block at the existing loop boundary. IDO keeps
the current actor index in fp and emits 155 of 160 words directly, up
from 150. The five remaining differences swap s6 and s7 for the table
base and loop bound at word indices 30, 34, 36, 80 and 107.

## Verification

- [The verifier](../../scripts/verify-proximity-cone.py) checks the exact
  five register changes, 19 relocation sites, 88-byte frame, retail slot
  and dispatcher. The packed scale and pool checks passed. All 209 other
  definitions and the fitted object remained unchanged.
- The proximity cone oracle ran 105 cases each on raw, fitted and retail
  code, plus 12 rebases. Each body covered 158 words. Native UBSan runs
  passed 105 cases and 18 mutation controls each at -O0, -O2 and -O3.
  These checks model helpers and do not establish hardware behavior.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,859 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,503 modifying
guards and 2,704 checks. No assembly classification changed.
