# Record ring wraparound - 2026-12-31

[drawRecordRingRibbon](../../conker/src/game/generated_204660.c#L554)
(func_151D80C4) reuses the initial vertex alpha temporary to compute
the last slot when the ring wraps. It also writes the slot back to index
for the next iteration. An earlier candidate omitted this assignment and
was rejected. Direct matches rose from 222 to 240 of 405 words.

## Verification

- The 208-byte frame, 16 relocation sites, six calls, 22 adjacent
  definitions and data sections were checked. The fitted object stayed
  byte-identical.
- scripts/verify-record-ring-ribbon.py checked all 165 guards, the linked
  slot and 560 live-value obligations across 383 reachable nodes. The
  proof checked 404 words and separately verified the unreachable load
  at 0x1A8 against the delay slot at 0x164 in each stream. Five instruction
  mutations failed on both the previous and current compiler output.
- [Renderer tests](../../tools/tests/test_game_record_ring_renderer_recovery.py)
  passed 988 guest cases, 512 cursor boundary cases and 1,086 SDK32
  cases at -O2. Required vertex accesses and the final lookahead were
  checked. These checks do not establish identical intermediate state on
  memory faults. No hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,683 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,327 modifying
guards and 2,704 checks. No assembly classification changed.
