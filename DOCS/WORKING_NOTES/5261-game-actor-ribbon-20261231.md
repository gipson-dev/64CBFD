# Six-segment actor ribbon - 2026-12-31

[drawActorRibbon](../../conker/src/game/generated_1FA770.c#L2160)
(func_151D014C) uses phase for the midpoint Y offset before the cross
product. The loop initializes phase separately and uses dy for its step.
Direct matches rose from 128 to 139 of 489 words. The compact pool lost
one duplicate 1/6 constant and alignment padding. All seven remaining
floats agree with the retail pool.

## Verification

- [Slot verifier](../../scripts/verify-actor-ribbon.py) checks fresh IDO
  output, the 328-byte frame, 38 relocation sites, 350 guards, constant
  bindings, dispatcher and linked slot. All 48 neighbors were unchanged.
- The symbolic model compared ten paths. Raw word 225 uses bc1f with
  a private stack store in the delay slot. Retail word 224 uses bc1fl
  with a register transfer. Both jump to word 229. The comparison
  checked the same condition and subsequent effects while accounting for
  that encoding difference and the existing reversed pair of global reads.
- The guest model passed 544 cases on each of retail, compiler and fitted
  code, including dispatcher calls. Direct runs reached 487 retail words.
  The SDK32 fixture ran 256 vectors directly and through the caller at
  -O0, -O2 and -O3. All 30 negative runs detected the mutations. Helpers
  were modeled. No live rendering or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,640 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,284 modifying
guards and 2,704 checks. No assembly classification changed.
