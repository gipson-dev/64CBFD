# Game actor context scheduling

[updateActiveActorContexts](../../conker/src/game_77AD0.c#L293)
is the native name for `func_1504ADD0`. Initializing the slot counter
inside the enable check lets IDO assign the slot to s0 and the actor
pointer to s1. This preserves the 25-slot traversal, signed player limit
and six-byte fallback input. Compared with [Note 2185](2185-game-actor-context-overflow-match-20261108.md),
direct matches rose from 29 to 34 of 73 words. The 88-byte frame and
16 relocation sites remain intact.

The [actor context verifier](../../scripts/verify-actor-context-loop.py)
preprocesses and compiles the current owner, checks the guards and linked
slot and tests the call at 0x15019218. All 908 guest cases and 90 caller
cases passed. The 725 interrupted memory accesses compare the fitted code
with retail. The raw compiler output is checked for normal execution only.
The native harness passed 644 cases per profile at -O0, -O2 and -O3 and
detected 15 negative controls. Helpers were simulated.

Both compiler profiles preserved all neighboring code. The private link
and focused production rebuild preserved the baseline ELF, all 1,475
object hashes, the map, binary and progress CSV. All 5,919 converted
functions match at link time. The 67,108,864-byte US ROM passed with
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
