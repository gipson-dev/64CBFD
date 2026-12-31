# Actor axis blend - 2026-12-31

[updateActorAxisResponse](../../conker/src/game_77AD0.c#L2744)
(func_150511E8) now ends the optional turn blend with an explicit
block boundary. IDO completes both floating-point updates before
reloading the step flags. The branch to blendComplete costs no
instructions. Words 81 through 91 now match directly, bringing the
compiler match from 132 to 143 of 220 words. The remaining 77 guard
rows are unchanged.

## Verification

- Compared the original and new compact objects. All 57 other definitions,
  data and read-only data matched. Only the 11 recovered words changed.
  The 112-byte frame and 26 relocation sites were preserved. The fitted
  object matched after including the actor and input compiler profiles.
- [The verifier](../../scripts/verify-actor-axis-response.py) checks
  the caller at 0x150592A8, direct span, guard coverage and linked slot.
  The complete native function matched the saved 4,096-case trace at
  -O0 and -O2 with modeled helpers.
- A separate MIPS emulation check ran only words 74 through 91 from
  the raw object, identical to retail. With seed 48, 4,096 sets of
  primary, secondary, initial axes, scale and blend values in [-20, 20]
  reproduced both stores using single precision after each operation.
  The flag reload matched all four combinations of bits 19 and 20.
  No hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,848 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,492 modifying
guards and 2,704 checks. No assembly classification changed.
