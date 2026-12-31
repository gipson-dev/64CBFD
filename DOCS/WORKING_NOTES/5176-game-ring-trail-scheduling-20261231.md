# Ring trail scheduling - 2026-12-31

[drawRingTrail](../../conker/src/game_1897A0.c#L176) (func_1515C6F4)
now emits 386 of 554 words directly, up from 365. An IDO-only label
separates wrapping the newest sample from selecting the previous one.
The C operations and compiler profile are unchanged.

The [register check](../../tools/tests/game_ring_trail_1515c6f4_native.py)
reverses the t3/t4 pointer swap at 22 instructions and requires the
previous raw hash and vertex rotation proof. At offset 0x334 the base
now matches but the store still uses t9 instead of t7. That guard
remains among the 168 checked by the [verifier](../../scripts/verify-ring-trail.py).
The 320-byte frame, 17 relocation sites, seven neighboring functions
and full fitted object are unchanged.

## Verification

- The retail entry reference at ROM offset 0x22ED84 and linked slot at
  0x189BA4 passed. Raw and retail MIPS agreed in 1,024 cases. A texture
  mutation failed as expected. Native SDK32 checks covered 256 combinations
  of view, head, count and allocation failure at each of -O0 and -O2.
  These tests model helpers and do not cover hardware or gameplay.
- Production preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked functions match with zero drift.
  The ledger has 66,758 modifying rows and 2,704 checks.
  The complete 67,108,864-byte US ROM matched SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
