# Direct compiler match for the quad effect

[spawnQuadEffectFromDispatchRecord](../../conker/src/game_40490.c#L788)
(`func_1501474C`) rotates four corners and builds a 64-byte effect payload.
The four code bytes come from the word at record offset 0x18, least
significant byte first. Explicitly masking all four reads with 0xFF
preserves the byte stores and lets IDO reproduce the factory argument
schedule. The earlier [guarded match](2769-game-record-quad-effect-initializer-guarded-byte-match-20261129.md)
needed 21 corrections. The same -O2 -g3 profile now emits all 261 words
and eight relocation sites directly with the original 176-byte frame.

Run `python3 -B scripts/verify-record-quad.py` on Linux after the US build.
It recompiles the owner, rejects guard rows for this function and compares
the raw object with the padded object and linked US slot at ROM 0x41BFC.
Both trigonometric constants are checked against the US data bytes.

The guest replay covers all 249 reachable instructions in 567 cases,
including 25 expected faults. Twelve instructions on unsigned conversion
paths are unreachable after byte masking. The SDK32 replay compares
the direct callback and the existing dispatcher over 413 cases each
at -O0, -O2 and -O3. All 2,478 executions passed and all six negative
controls failed as expected. The helpers are simulated. These results
do not establish gameplay or hardware behavior.

Only the 21 formerly guarded instructions changed in the compact owner.
All 31 neighboring functions and the complete padded object were unchanged.
Production preserved all 1,475 object hashes, the ELF, map, binary and
progress CSV. All 5,919 converted functions match without address drift.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
