# Game projectile joint transform - 2026-12-31

[releaseAnimationProjectile](../../conker/src/game_981E0.c#L3459)
(func_15073FA0) now emits 420 of 425 words directly, up from 411 in
[Note 4894](4894-game-projectile-release-schedule-20261229.md).

The joint matrix pointer and first random draw have disjoint lifetimes.
A local union lets IDO share their stack slot and keep the 136-byte frame.
An IDO-only label after the transform separates the owner reload from
argument setup. Only words 87 through 92 and 95 through 97 changed.
All nine now match retail with their relocations. The other 325 raw
definitions and data sections were unchanged. Three guards still select
v1 for the command at words 122, 131 and 140. Two order the speed reload
and owner address at words 178 and 179.

The [regression](../../scripts/verify-15073fa0-release.py) checked both
direct calls and event 155 across 768 cases each for retail, raw IDO and
linked code. The private SDK32 fixture passed 432 cases per profile at
-O0, -O2 and -O3. Guest and native tests each detected three mutations.
Helpers were modeled. No gameplay or hardware test ran.

Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without drift. The
ledger contains 66,350 modifying rows and 2,704 checks. The US ROM
matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
