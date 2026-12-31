# Actor palette phase loop - 2026-12-31

[updateActorTexturesAndPalettes](../../conker/src/game_83300.c#L4237)
(func_15061B4C) now has explicit block boundaries at the start and end
of the model-dependent palette update. The first keeps setup after
the model check. The second lets IDO finish the update flag store
before branching out of the case.

Words 241 through 264 now match directly, including the four-phase
loop, helper call and delay slots. IDO emits 544 of 554 words directly,
up from 520. Ten guards remain for address setup, operand order, the
rate copy and model load, and frame constants.

## Verification

- The assembly preprocessor, three literal units and pool verification
  passed. The other 85 definitions and the fitted object stayed intact.
  The frame remains 184 bytes with 56 relocation sites.
- The [actor visuals test](../../tools/tests/test_game_actor_visuals_15061b4c.py)
  checked both callers, the direct span and the full instruction schedule.
  Raw and retail guest traces agreed across 256 cases. The native runs
  at -O0, -O2 and -O3 matched the retail traces. All three source mutations
  changed the trace. Helpers are modeled. No gameplay or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,864 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,508 modifying
guards and 2,704 checks. No assembly classification changed.
