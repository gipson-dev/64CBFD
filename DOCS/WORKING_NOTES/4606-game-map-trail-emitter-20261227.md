# Game map trail emitter guard reduction

[emitMapTrailParticles](../../conker/src/game_131F30.c#L480) (func_151058B4) now needs 10 guards instead of 47. Declaring the emitter first and the two random samples before the scratch structure makes IDO place all scratch fields at their retail stack offsets. The scratch structure keeps the header, particle packet and bounds together. Separating the locals broke their relative addresses in the optimized native test.

The raw function still allocates 0xF8 bytes instead of 0xF0. Two guards adjust frame entry and exit. Eight more schedule the constants and range loads. Both versions contain 197 words and 25 relocation sites. No compiler-only credit was added.

## Verification

[verify-map-trail-emitter.py](../../scripts/verify-map-trail-emitter.py) compares a fresh compile with the fitted object and checks the linked emitter and caller func_15105848 against the US image.

- 140 guest cases and 40 caller cases passed. Each guest stream visited 196 words. The division break at offset 0x1C4 is unreachable. All defined packet and header bytes agreed. Padding differed and 68 cases observed different read order before fitting.
- Native SDK32 passed 68 cases each at -O0, -O2 and -O3 and rejected eight negative controls. This does not establish live gameplay behavior.
- The other ten raw functions in the unit stayed unchanged. Existing IDO warnings at lines 314 and 316 are outside this function.
- All 1,475 object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,770 guard rows remain across 929 Game, 56 Init and one Debugger function.
