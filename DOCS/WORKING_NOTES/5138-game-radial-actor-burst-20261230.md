# Radial actor burst recovers the retail frame

[emitRadialActorBurst](../../conker/src/game/generated_DC360.c#L32)
(`func_150AEEB0`) builds up to 30 requests, stopping on factory failure.
The packet defaults persist across iterations. Scale is sampled once, while
positions can change during each random call. Sampling the vertical rise in
a separate statement sequences the actor Y read after the call. An earlier
41-guard variant failed all three native profiles when the random provider
changed Y. It was discarded.

The compiler now allocates 288 bytes instead of 304. The render packet
sits at sp+0xBC, the payload at sp+0xE4 and the request at sp+0x104.
The factory result feeds the null test directly. The success path decrements
the remaining count and both horizontal components share the same product.
The compiler emits the opening 46 words and the last 24 words directly.
Thirteen guard sites retired and none were added. The remaining 50 cover
byte-angle handling, the request pointer, integer and floating-point
register choices and scheduling. The second random call in the angle
pair moves one word, retaining its target and order. All 13 bindings survive.

Run `python3 -B scripts/verify-radial-actor-burst.py` with the US build
to check both caller sites, the frame, render argument, ledger and linked
784-byte slot. Private replay passed 622 guest cases covering 193 of 196
words. Three divide-by-zero traps are unreachable with constant divisors.
Another 146 connected cases exercised the two callers, factory and memcpy.
Native replay passed 437 cases each at -O0, -O2 and -O3.

The neighboring routine retained its raw bytes and relocations. The fitted
object, all 1,475 object hashes, ELF, map, binary and progress matched the
baseline. All 5,919 converted functions matched with zero drift. The
67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
