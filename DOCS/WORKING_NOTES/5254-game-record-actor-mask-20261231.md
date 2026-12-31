# Pending actor dispatch scheduling - 2026-12-31

[dispatchPendingRecordActors](../../conker/src/game/generated_13D350.c#L1376)
(func_15114188) tests the live record mask before scanning up to 25 actor
slots. The scanActors label gives IDO a block boundary without adding a
jump. Both mask branches at offsets 0x78 and 0x80 now match directly.
The compiler matches 35 of 112 words, up from 33. The remaining 77 guards
preserve the retail register assignments and scheduling.

## Verification

- The 64-byte frame, 11 relocation sites, 33 neighboring definitions,
  data and read-only data were checked. The fitted object stayed identical.
- The [guest oracle](../../tools/tests/game_record_actor_mask_dispatch_15114188_guest.py)
  ran 2,096 cases each on retail, previous raw, candidate raw and fitted
  code. All four covered 112 words and agreed on visible state, memory
  accesses and calls. The caller window passed 72 executions.
- The [native fixture](../../tools/tests/game_record_actor_mask_dispatch_15114188_native.py)
  ran 1,216 cases per profile at -O0, -O2 and -O3 with trapping UBSan.
  All seven negative controls failed as expected. A private driver supplied
  the current source boundary and objects to the historical tests.
  No hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,754 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,398 modifying
guards and 2,704 checks. No assembly classification changed.
