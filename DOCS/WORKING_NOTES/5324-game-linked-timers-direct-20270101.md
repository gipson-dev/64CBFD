# Linked actor timers match directly

[updateLinkedActorEffectTimers](../../conker/src/game/generated_10CD70.c#L278)
(`func_150DFEFC`) scopes the signed countdown to its burst and uses
`random2` for the first timer's header call. The burst overwrites that
local before consuming it. The draw order is unchanged. These two changes
recover the full 241-word slot and all 22 relocation sites without the eight
guards from [Note 2899](2899-game-linked-actor-timer-effects-guarded-match-20261205.md).

[The verifier](../../scripts/verify-linked-actor-timers.py) compares fresh
compiler output with the production object, linked ELF and US image. The
383 guest cases reached 237 words. The exclusions are the duplicate path
and nonzero-divisor break instructions at word indices 29, 132, 173 and 177.
The dispatcher suite exercised all 45 caller words in 192 cases. The fault
suite compared 248 first-access cut pairs and 248 sparse pairs.

The native SDK32 suite ran 512 cases per route, directly and through the
callback, at -O0, -O2, -O3 and with LTO. It rejected all five negative
controls. Native checks cover the five initialized header bytes. The
guest suite checks all six bytes. These checks do not establish hardware
floating-point or gameplay acceptance.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
