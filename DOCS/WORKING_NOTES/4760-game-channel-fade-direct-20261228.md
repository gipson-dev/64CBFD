# Game channel fade - 2026-12-28

[updateActorChannelFades](../../conker/src/game_83300.c#L4091)
(func_150617BC) now emits all 108 words and ten relocation sites directly.
All 11 guards from [Note 2739](2739-game-channel-fade-transition-updater-guarded-byte-match-20261127.md)
are gone. IDO retains the original 32-byte frame under the existing O2/g3
profile. No changes to the Makefile or assembly were needed.

A set mask bit fades its channel toward zero. The other channels rise to
255. With a zero gate the actor steps by 50 and saturates at the endpoint.
A nonzero gate selects the endpoint immediately. Keeping the clamp inside
the stepping path and reading the byte through the cursor restores both
branches and their delay slots. The signed inclusive bound remains live
across iterations. Negative bounds skip the channels while leaving the
transition callback active.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-channel-fade-direct.py`.
The verifier binds the historical behavior fixtures to the current source
and compares raw IDO, production object, linked ELF and US ROM instructions.
It checks the 105-word caller func_150619A8 and replays 384 connected runs.
The 3,740 guest cases per stream exercised all 106 reachable words with
122 access fault comparisons. The native 32-bit SDK harness passed 522,754
cases per profile at -O0, -O2 and -O3 and rejected ten mutations. Gameplay
and physical hardware remain untested.

All 90 neighboring raw definitions retained their bytes and bindings.
The native inventory verified 830 names. The two existing IDO warnings in
the unit remained outside the changed routine. Independent and production
links preserved the ELF, all 1,475 object hashes, 20,292 symbols, map,
binary, progress CSV and full Make plan. All 5,919 linked functions match
without drift. The inventory retained 132 assembly entries. The complete
67,108,864-byte US ROM verified against SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
