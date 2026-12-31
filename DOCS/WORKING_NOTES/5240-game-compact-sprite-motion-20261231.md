# Compact sprite motion - 2026-12-31

[updateCompactSprite](../../conker/src/game_1944C0.c#L488)
(func_15167E0C) multiplies the tick count by the signed velocity for Y
and X using unsigned 32-bit arithmetic. The Z delta is calculated before
packing its integer and fractional coordinate. The three tick reads
remain after stores one, three and five in the motion block.

Of 512 source arrangements tested, the selected one raises the direct
count from 159 to 162 of 195 words. The three removed guards introduce
no replacement sites. The remaining 33 rows all modify instructions.

## Verification

- The [motion verifier](../../scripts/verify-compact-sprite-update.py)
  checks the raw digest, symbolic stores, tick dependencies, branch and
  live registers. The 32-byte frame, 11 bindings, 41 other functions,
  data sections and fitted object are unchanged.
- Private guest replay ran 3,477 cases per stream and 24 rebased cases.
  Words 122, 128, 158, 164 and 175 were unvisited in both streams.
  The native harness used the candidate body and current record layout
  for 2,710 cases each at -O0, -O2 and -O3 with 24 mutation controls.
  The historical source hash was not used to credit the new candidate.
  Callback effects are modeled. No gameplay or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,916 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,560 modifying
guards and 2,704 checks. No assembly classification changed.
