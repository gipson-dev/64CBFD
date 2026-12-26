# Game timed quad emitter and paired resource effects

| Function | Name | Words | Frame | Guards removed |
| --- | --- | ---: | ---: | ---: |
| `func_150E5AE0` | `updateTimedQuadEmitter` | 313 | 208 | 3 |
| `func_150EBC80` | `emitPairedResourceEffects` | 142 | 152 | 6 |

## Compiler recovery

The call from `func_150EA8E0` at US offset `0x117D9C` updates a timed intensity envelope and submits camera-relative quads. Recovering the first radians conversion as a literal at `D_800A1170` frees the register IDO needs for the five-degree threshold. The other five constants retain their existing bindings. The slot ends with three zero alignment words.

The resource query `func_150EB484` calls the paired effect at `0x1189E4`. Its separate translation unit keeps the original record and helper declarations in a shared header. IDO binds the 1.640999913f literal to `D_800A14FC`. Native builds read that word directly so callbacks can change it before the loop. Both paths take the snapshot after the first three submissions. The effect runs twice, advancing Y by half the original height each time.

## Validation

Both private objects matched exactly, including 455 raw instructions and 55 relocation bindings. Each altered literal was rejected. Tools commit `ded6cca7` adds current-source tests and reuses the earlier paired-effect oracle. Run from the checkout with the project test dependencies and local baseline inputs.

```sh
python3 -B -m unittest -v tools.tests.test_game_timed_quad_emitter tools.tests.test_game_resource_effect_pair_live
```

Six checks passed. The guest tests exercised 264 emitter and 799 paired-effect cases. Native32 repeated both sets at -O0, -O2 and -O3. Incorrect height, timer and native constant snapshot controls failed as intended. The tests use controlled callbacks. No live gameplay test was performed.

Production Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match with zero drift. The inventory retained 132 assembly slots. Independent US ROM verification matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

All eleven candidates from the first literal scan are now direct matches. The ledger contains 92,304 rows across 1,234 functions (1,171 Game, 59 Init and four Debugger).
