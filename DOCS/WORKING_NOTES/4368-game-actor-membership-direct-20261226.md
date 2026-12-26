# Actor group membership directly from C

[Note 2183](2183-game-actor-list-query-match-20261108.md) documented the guarded match for func_150229E4. Its native alias is queryActorGroupMembership.

The query rejects null and inactive actors and always checks the group zero list first. Type 4 selects group one. A nonzero owner slot selects the linked identity using the struct127 stride. Each enabled eight-byte descriptor must have kind 2 and the selected actor ID. The result is 1 for direct membership, 2 for linked membership and 0 otherwise.

Keeping the address of the selected enable list and indexing both descriptor fields directly recovers all 73 words and ten relocation sites without the 55 guards. Both compiler profiles preserved the other 56 functions and their relocations.

Run `python3 -B scripts/verify-game-actor-membership.py` under WSL. The suite passed 1,428 guest cases, 113 access cuts and 66 bounded cases across 11 caller windows. It reached 71 words and checked the two unexecuted words by value. Native UBSan checks passed 1,314 cases per profile at -O0, -O2 and -O3 with 11 negative controls. These checks do not cover full caller execution or live gameplay.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,962 guard rows remain across 1,176 functions, including 1,118 Game, 57 Init and one Debugger function.
