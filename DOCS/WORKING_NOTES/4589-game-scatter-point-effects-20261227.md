# Game scatter point effects direct match

[scatterPointEffects](../../conker/src/game/generated_10C170.c#L58) (func_150DECC0) now emits all 413 instructions directly from IDO. The function captures the current player's heading before declaring the effect and burst descriptors, then initializes both unit fields with one chained assignment. This restores the retail setup schedule and removes all 33 guards. The 392-byte frame and the two other functions' raw instructions and relocations are unchanged.

The [script dispatcher](../../conker/src/game/generated_C9EC0.c#L453) passes the point, slot 255 and context 1 for selector 999. The scatter command emits fifteen effects, submits a burst, and copies the point into a child only if allocation succeeds.

## Verification

- Run `python3 -B scripts/verify-150c01dc-impact.py` after building. It checks zero guard rows, all 57 bindings, nine consecutive single-precision literals at D_800A0F04 and all 1,652 bound bytes against US Game text.
- Run `python3 -B -m unittest tools.tests.test_game_scatter_command tools.tests.test_game_script_effects`. Both passed on the completed ELF. The scatter fixture exercises a different selector and both child allocation outcomes with modeled engine helpers.
- A private SDK32 fixture passed 256 cases per profile at -O0, -O2 and -O3 with UBSan. It checked heading capture, slot and context, random draw counts and ordering, effect fields, the burst and conditional copy. Changing the paired unit values to 2.0f failed as expected. No live gameplay claim is made.
- The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,078 guard rows remain across 937 Game, 56 Init and one Debugger function.
