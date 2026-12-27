# Game scaled sprite

[drawScaledSprite](../../conker/src/game/generated_196DB0.c#L92) (func_15169A48) uses the two-word render-mode table layout also declared in game_169510.c. Indexing the pair directly and separating the fixed mode bits restores the instruction schedule. All 135 words, the 104-byte frame and eight relocation sites match. All 31 guards were removed.

## Verification

- The [scaled sprite regression](../../scripts/verify-scaled-sprite.py) checks signed phase, source coordinates, colors, render state, provider arguments, mutable inputs and cursor advancement. The 476 guest cases reached every instruction except the duplicate store after an unconditional branch. The 81 dispatcher cases use the original range selector and cover both callback sites. The fixture selects column 94 explicitly and tests alternate draw modes.
- Native tests cover 355 cases per profile with SDK32, LTO, strict aliasing and UBSan at -O0, -O2 and -O3. Changing the mask, selecting the first mode word twice or shifting an unsigned phase produced incorrect output as expected. Provider calls are modeled.
- All 1,475 production object hashes, the ELF, map, binary and progress CSV stayed identical. All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The build still reports duplicate Make recipes. No gameplay or hardware testing was performed.

85,306 guard rows remain across 954 Game, 56 Init and one Debugger function. Compiler-only matches now total 4,292 Game, 436 Init and 180 Debugger.
