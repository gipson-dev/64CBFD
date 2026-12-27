# Game directional particle

[emitDirectionalParticle](../../conker/src/game/generated_10CD70.c#L390) (`func_150E03F8`) emits 120 of 128 words directly, up from 112. Reordering six scalar declarations recovered the original stack offsets for the two integer draws and the floating-point draw. The call sequence, arithmetic, 144-byte frame and 22 relocation sites are unchanged.

Eight guards remain. Words 34, 42, 47, 50, 55, 58, 61 and 63 exchange the roles of $f2 and $f12 for speed and multiplier. The verifier checks every word after that substitution without remapping any stack location. See [Note 2897](2897-game-directional-randomized-particle-guarded-match-20261205.md) for the original contract.

## Verification

Run `python3 -B scripts/verify-directional-particle.py` with the Note 2897 baseline and a current build. The test uses the current submission prototype in the native harness. Both private and installed checks passed.

- 360 guest cases per stream covered all 128 instructions, all four rounding modes, all 17 submission words and the 36 vector bytes. The caller test passed 384 cases across the 64-word window.
- 8,192 native executions passed across direct and indirect routes at -O0, -O2, -O3 and -O2 with LTO. Eight mutations were rejected. The floating-point model uses masked SSE and modeled providers. No hardware or gameplay test was run.
- Both compiler profiles reproduced the complete 13-function production object through the padder. All 1,475 object hashes, ELF, map, binary and progress CSV were preserved. Duplicate Make recipe warnings remain.
- All 5,919 linked C functions match without drift. Assembly retention stayed at 132 entries. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,418 guard rows remain across 1,009 Game, 57 Init and one Debugger function.
