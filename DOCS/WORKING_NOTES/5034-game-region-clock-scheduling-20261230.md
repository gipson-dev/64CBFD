# Game region clock scheduling

The region emitters for [mode 3](../../conker/src/game_39750.c#L35)
and [mode 4](../../conker/src/game_39750.c#L125) now finish the vertical
scale store before sampling the clock for the angle. IDO folds the
explicit jump away and emits a NOP in the clock call delay slot.
This also restores the two loop branch offsets in each function.

| Mode | Compiler words | Relocations | Guards before | Guards now |
| --- | ---: | ---: | ---: | ---: |
| 3 | 327 | 39 | 11 | 7 |
| 4 | 368 | 45 | 11 | 7 |

Each remaining group covers five height scheduling words and two words
for the nearer bound selection. Both routines still count as guarded.

## Verification

[Region tests](../../tools/tests/test_game_region_emission.py) checked
the linked code, callback slots and deterministic clock and random
draws for 256 cases per mode, including mode 0. A private freestanding
32-bit GCC harness replayed modes 3 and 4 against the same fixtures
at -O0, -O2 and -O3. It checked alternating clock and random calls,
the first 20 descriptor floats, the model ID and submission arguments.
All 512 cases passed per profile. No live rendering test ran.

All five neighboring routines retained their compiler code and bindings.
The private object and ELF matched baseline. Focused Make preserved
all 1,475 production object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched with zero drift. The 67,108,864-byte
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
