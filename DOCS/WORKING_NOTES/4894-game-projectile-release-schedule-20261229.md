# Game projectile release schedule

[releaseAnimationProjectile](../../conker/src/game_981E0.c#L3445) (func_15073FA0) now emits 411 of 425 words directly, up from 404 in [Note 3969](3969-game-projectile-release-20261224.md). This is still a guarded function.

Assign the mode byte at 0x232 before setting the health bit at 0x1CA. The fields are distinct and nonvolatile with no intervening call. IDO now uses the retail registers at words 329, 349 and 415 through 419. Both versions have a 136-byte frame and identical 73 relocations. All 325 other raw definitions in the current owner are unchanged. Eleven guards still schedule transform arguments and owner reloads, and three still select the command register.

The [regression](../../scripts/verify-15073fa0-release.py) checks the remaining 14 offsets against actual linked differences. Both direct calls and animation event 155 passed 768 cases per stream on retail, raw IDO and linked code. Three guest mutations were rejected. The private Note 3969 native fixture needed the existing func_151A3390 declaration added to its extracted preamble. It passed 432 cases per profile at -O0, -O2 and -O3 and rejected three mutations. The tests prepare caller state and model helper endpoints.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
