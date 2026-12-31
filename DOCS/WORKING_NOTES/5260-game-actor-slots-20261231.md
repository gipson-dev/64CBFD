# Actor slot state updates - 2026-12-31

[advanceActorSlotStates](../../conker/src/game/generated_B3020.c#L2180)
(func_1508A6FC) uses started for the initial activity mask. The later
timer path unconditionally resets it before testing for a transition.
IDO now sets the third argument in a2 directly. Direct matches rose
from 334 to 347 of 678 words. The fitted code still needs 331 guards.

## Verification

- Both compiler profiles preserved the other 68 definitions and data
  sections. The 288-byte frame and 62 relocation sites were retained.
  The fitted object matched the previous production object.
- [Schedule test](../../tools/tests/test_game_actor_tick_schedule.py)
  checked the current IDO output, mapped the changed schedule back to
  the previous checked input and applied the existing layout verifier.
  The resulting words and relocations agree with the fitted function.
- The guest model passed 262 cases including first-seen slots, timer
  transitions and helper mutations. It visited 660 of 678 retail words.
  In 58 additional cases helpers deliberately wrote to private stack
  slots. The new and previous raw routines gave the same public results
  and access traces. Raw code still differs from retail for some of those
  private writes. The fitted and retail routines agreed in full state.
- The SDK32 fixture passed 57 cases each at -O0, -O2 and -O3 with UBSan.
  Three source mutations were detected. No hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,651 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,295 modifying
guards and 2,704 checks. No assembly classification changed.
