# Game double-quad initializer scheduling

[spawnDoubleQuadEffect](../../conker/src/game/generated_193430.c#L94)
(`func_15166118`) allocates a 0xA8-byte effect, initializes two quads and
publishes the full-width world coordinates. [Note 1916](1916-double-quad-effect-guarded-match-20261031.md)
covers the original recovery and caller.

Initializing the quad index before its vertex cursor and folding the
jump to the lifetime assignments recovers the retail register allocation
through the loop. IDO emits 53 of 59 words directly with a 32-byte frame
and the two call relocations intact. All four neighbors retain their raw
bytes and bindings.

The raw code writes 1 at effect +0x9E through v0, then loads lifetime and
the three coordinates from the stack. Retail loads them first, reusing
v0 for lifetime, then writes the same flag through the allocator result
saved in t0. Six expected-word checks at +0x8C through +0xA0 preserve
this order. The padder rejected a stale expected word at each site.

Run [verify-double-quad.py](../../scripts/verify-double-quad.py) from
the repository root with Python 3. It checks the exact two schedules,
the guard ledger and the linked slot against the US image. The 1,576
guest cases compare both stack alignments and allow only the described
movement of the flag write in raw traces. The installed code matches
retail at 106 access boundaries. Raw fault order can differ. The original
caller window passes 128 cases. Native checks cover 262,144 cases at each
of -O0, -O2 and -O3. Both IDO and native checks reject 14 mutations.

Private and production links reproduced the baseline ELF. All 1,475
object hashes remained unchanged. The recount found 5,919 linked matches
and zero drift. The 67,108,864-byte US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
