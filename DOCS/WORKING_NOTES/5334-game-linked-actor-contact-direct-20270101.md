# Direct match for linked actor contact

[applyLinkedActorContact](../../conker/src/game_77AD0.c#L3366)
(`func_15052F9C`) now stores the heading on the linked actor before
reading it into the local used for the remaining heading stores and
signed quarter turn. Both fields have the same unsigned 16-bit type.
IDO selects v0 for all seven sites left in
[Note 5333](5333-game-linked-actor-contact-20270101.md).

[The verifier](../../scripts/verify-linked-actor-contact.py) requires zero
guards, all 184 direct words, 14 relocation sites and the call at
0x1505501C with its delay slot. The primary, actor and input compiler
profiles each retained 67 neighboring bodies and their relative
relocation sites.

Across 1,024 guest cases the raw code matched retail callback arguments,
state and ordered writes, covering all 184 words. The native fixture
passed 1,024 cases each at -O0, -O2 and -O3. It uses low addresses for
the node returned as an SDK32 integer. GCC warns about that integer to
pointer conversion. General 64-bit pointer handling remains unverified.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
