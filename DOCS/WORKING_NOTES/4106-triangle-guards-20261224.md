# Direct triangle counting and scratch partition matches - 2026-12-24

The production guard table lost 24 rows. Both functions were already counted as converted and linked exact, so the README totals stay unchanged.

| Function | IDO words | Relocations | Guards removed |
| --- | ---: | ---: | ---: |
| func_15002754 | 41 | 15 | 10 |
| func_150027F8 | 32 | 0 | 14 |

## Source changes

func_15002724 adds the number of triangles returned by func_150027F8 to D_800DBE38. Initializing the record index and total before loading the first signed opcode gives IDO the original register allocation. Each command consumes eight bytes. The result counts triangles, including four for each 0x1x packet.

func_15002754 retains the active context index and reads the unsigned count directly in each size expression. IDO still captures the count once, after publishing the aligned cursor. The three regions use 12, 8 and 4 bytes per triangle. The count is cleared after func_1510F800 returns. This supersedes the guard requirements in Notes 500 and 1647.

## Checks

- `python3 -B scripts/verify-scene-allocation.py` compares both raw functions and all relocations to the production object. The neighboring triangle and allocator checks passed.
- `python3 -B scripts/verify-15001460-bounds.py` runs the actual counting and partition code through the caller in 54 cases per image. Native tests cover a null list, all 256 opcode values, the terminator and a mixed stream. GCC passed at -O0, -O2 and -O3 with undefined-behavior traps.
- The native fixture from tools/tests/test_game_scratch_partition.py ran the new partition body on 828 in-range cases at each of those three optimization levels.
- The private padded object matched the previous guarded object byte for byte. The focused production Make rebuild kept all 1,475 objects, the map, progress CSV, extracted image and ELF identical. The inventory verified 541 original slots and the ELF recount confirmed all 5,919 converted slots match.
- `python3 -B scripts/verify-us-rom.py` independently reproduced the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
