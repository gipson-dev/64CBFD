# Linked actor contact

[applyLinkedActorContact](../../conker/src/game_77AD0.c#L3366)
(`func_15052F9C`) initializes mode in the interaction-state branch and
uses the heading just stored on the linked actor for the signed quarter
turn. Grouping the flags update before the run disable and assigning the
action before clearing the actor pointer restores the retail schedule.

IDO now emits the complete 184-word slot, including 177 direct words.
The 43 guards from [Note 3308](3308-game-linked-contact-match-20261218.md)
are replaced by seven register changes. Three heading loads and four
uses select v0 in retail and t3 in the raw compiler output. No words
are inserted or omitted. The function still counts as guarded.

[The verifier](../../scripts/verify-linked-actor-contact.py) checks the
heading fields, every ledger entry, all 14 relocation sites, the full
linked slot and the call at 0x1505501C with its delay slot. The primary,
actor and input compiler profiles each retained 67 neighboring bodies
and their relative relocation sites.

Across 1,024 guest cases the raw code matched retail callback arguments,
state and ordered writes, covering all 184 words. The native fixture
passed 1,024 cases each at -O0, -O2 and -O3. It uses low addresses for
the node returned as an SDK32 integer. GCC warns about that integer to
pointer conversion. General 64-bit pointer handling remains unverified.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
