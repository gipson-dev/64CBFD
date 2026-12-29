# Game cached quad scheduling

[buildCachedActorQuad](../../conker/src/game_169510.c#L1346) (func_15140190) initializes the first corner in X, Z, Y order. The X load moves ahead of the matrix address setup. Both X and Y stay after the two conditional copies, which may change the dimensions. The earlier [scheduling screen](4647-game-actor-trail-player-effect-20261228.md) identified this tradeoff. Comparing raw and fitted instructions confirms that words 44 through 49 are a permutation. The four guards at words 44, 45, 46 and 49 restore retail order. All five call relocations and the 208-byte frame are unchanged.

## Verification

After a US build, run `python3 -B scripts/verify-cached-quad.py --replay` in WSL. The [verifier](../../scripts/verify-cached-quad.py) checks the full 134-word slot, the callback pointer at 0x80089E94 and the 40-word transform. Replay uses the [original tests](1049-game-cached-quad-builder-match-20261006.md) with current compiler output and source. The historical compiler snapshot still describes the original five guards.

The guest replay covered all 174 words across 864 cases per stream. The native 32-bit replay exercised 864 combinations and all 65,536 view bit patterns on allocation failure. Six compiled negative controls were detected. No hardware gameplay test was performed.

Independent fitting reproduced the full 59-function object and linked ELF. Production Make retained all 1,475 object hashes, the ELF, map, extracted binary and progress. All 5,919 converted functions match with zero address drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
