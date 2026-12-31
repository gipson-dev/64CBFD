# Game session reset scheduling - 2026-12-31

[resetGameSessionState](../../conker/src/game_3BA70.c#L25) (`func_1500E5C0`)
keeps both scalar resets in the original order. IDO folds the jump
after the first slot clear. Only words 49 through 52 change in the raw
object. Word 52 now stores zero to D_800D9894 with the retail relocation.
The schedule at words 49 through 51 still needs guards.

The 83-word function retains its 24-byte frame and 46 relocations.
There are now 17 guards, down from 18. Two check only relocation names.
The [verifier](../../scripts/verify-session-reset.py) checks all remaining
sites against the raw and fitted objects. The guest tests passed 24 cases,
882 access prefixes and the caller window. Native tests passed 24 cases
each at -O0, -O2 and -O3. All three rejected the shortened counter clear.

All 1,475 production objects, ELF, map, binary and progress CSV stayed
byte-identical to b928d6ab7. All 5,919 linked functions match. The
67,108,864-byte US ROM passed SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The alternate scalar swap reversed two observable stores. The fixed
scale and translation matrix swaps reversed the volatile identity
writes to indices 5 and 10. None of these swaps were adopted.
