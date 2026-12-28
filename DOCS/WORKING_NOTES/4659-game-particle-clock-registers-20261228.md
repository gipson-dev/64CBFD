# Particle clock registers - 2026-12-28

Both Game callbacks now compile directly. Each saves the first coordinate into the position vector before using x for the clock multiplier. A separate speed draw preserves the 144-byte frame and the clock read after the random call. IDO assigns the clock to f12 and the computed speed to f2. No changes to argument types, helper order, floating-point grouping or compiler flags were needed.

| Callback | Prior note | Direct words | Relocations | Guards removed |
| --- | --- | ---: | ---: | ---: |
| [emitDirectionalParticle](../../conker/src/game/generated_10CD70.c#L400) (func_150E03F8) | [4510](4510-game-directional-particle-20261227.md) | 128 / 128 | 22 | 8 |
| [emitRadialMotionParticle](../../conker/src/game/generated_1E73B0.c#L863) (func_151BC370) | [4593](4593-game-radial-motion-scheduling-20261227.md) | 132 / 132 | 22 | 8 |

## Verification

- Run python3 -B scripts/verify-directional-particle.py in WSL with the Note 2897 fixtures. The verifier now compares all bytes and relocation records directly and rejects any guards. The 360 guest cases per stream, 384 caller-window cases, 8,192 native executions and eight negative controls passed.
- Run python3 -B scripts/verify-150c01dc-impact.py to check the radial callback, its slot at 0x80089B0C and neighboring impact regressions. The Note 2942 fixtures also passed 512 cases per stream, 106 paired access cuts, 256 parent cases with 226 callback entries, 1,536 native executions and four negative controls.
- These checks use simulated helpers. They do not establish hardware floating-point or gameplay behavior. The separate seven-guard map trail variant still reverses two reads, as documented in Note 4568. It was excluded.
- The 12 and 55 other compact functions kept their original instructions and bindings. Both fitted objects were byte-identical. Combined production preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing pointer and duplicate recipe warnings persist.
- All 5,919 linked functions match without address drift. The retention audit passed for 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

4,966 of 5,919 functions (83.90%) are guard-free, including 4,349 Game, 437 Init and 180 Debugger. The remaining 82,345 rows cover 953 functions (897 Game, 55 Init and one Debugger).
