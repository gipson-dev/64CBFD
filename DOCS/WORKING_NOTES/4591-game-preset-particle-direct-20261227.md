# Game preset particle emitter direct match

[emitVisiblePresetParticles](../../conker/src/game/generated_10E240.c#L129) (func_150E114C) now emits all 263 instructions directly from IDO. The 35 guards from [Note 3184](3184-game-preset-particle-emitter-match-20261217.md) were removed. The particle and transform buffers are scoped to visible batches. The field at offset 0x54 is cleared alongside the other zero fields, and the per-particle locals are declared after computing the displacement between transformed endpoints. Hidden batches still drain the accumulator.

## Verification

- Run `python3 -B -m unittest -v tools.tests.test_game_preset_particle_emitter` under WSL after building. The linked test now requires zero guards and recompiles the complete source with the production flags. It compares the 1,052 instruction bytes and all 27 relocation sites with the fitted object, checks the five float literals and verifies the linked callback, slot 31 and dispatcher against the expected image data.
- All 1,044 guest cases passed. The only unvisited instruction was word 202, a divide-by-zero trap after the unsigned remainder by 17. The native SDK32 harness passed 225 cases per profile at -O0, -O2 and -O3. Engine helpers were modeled. No live gameplay claim is made.
- The frame remains 304 bytes. Both neighboring functions retained their raw code and relocations. The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,018 guard rows remain across 935 Game, 56 Init and one Debugger function.
