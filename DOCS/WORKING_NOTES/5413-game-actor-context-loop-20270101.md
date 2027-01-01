# Actor context loop

[updateActiveActorContexts](../../conker/src/game_77AD0.c#L293)
(func_1504ADD0) always starts at slot zero when enabled. Testing against
25 before the first iteration therefore preserves the 25-slot scan.
Of 576 loop and expression variants, the best moved the increment after
the dispatch call to retail word 58. Words 31, 54 and 57 now load the
limit instead of incrementing the slot and remain guarded. There are
37 modifying guards left. The 88-byte frame and six-byte fallback input
at offset 0x48 are unchanged.

## Verification

- [The actor context verifier](../../scripts/verify-actor-context-loop.py)
  checks all 73 words and 16 relocations. The 908 guest cases reached
  every word. A further 90 tested the call window in func_15019130.
  These checks model helper calls and do not establish raw fault timing.
- Each native build passed 644 cases at -O0, -O2 and -O3 with trapping
  UBSan. All 15 negative controls were effective.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5423-private.
