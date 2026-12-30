# Game actor trail stores

[emitActorParticleTrail](../../conker/src/game/generated_1FA770.c#L921) groups the two duration fields, the two alpha fields and the reserved byte with the selector. Keep these three pairs on shared lines. IDO with -O2 -g3 exchanges three pairs of independent stack stores while leaving the C statement order unchanged. Words 120, 122 and 124 now match directly.

The [shared regression](../../scripts/verify-actor-piece-spray.py) checks the complete caller at 0x15071A34, all 332 words, 48 relocation sites and the 15 packed floats. After binding the literals, 290 words match directly. The 64 guard rows cover 42 scheduling differences and 30 literal bindings with eight overlapping sites.

## Checks

- The private [Note 3046](3046-game-actor-trail-match-20261214.md) harness used the new instruction order. The trace comparison starts at the first actual store, now sp+0x14A. It checks all twelve disjoint stores in retail order. The raw instruction stream can differ during an interrupted sequence of private writes.
- Guest checks passed 228 executions across 76 profiles and 1,785 interrupted runs. The SDK32 fixture passed 114 positive runs and rejected 36 mutations across O0, O2 and O3. Lower-level services were modeled.
- Fifteen GNU links across five layouts passed with 332 instruction and 48 binding mutations. The other 51 owner functions and all 1,475 production objects remained byte-identical. The private and production ELF files agreed. The complete 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
