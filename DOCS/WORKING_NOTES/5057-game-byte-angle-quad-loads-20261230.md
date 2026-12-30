# Game byte angle quad loads

The [slot 5 callback](../../conker/src/game/generated_1BA1D0.c#L1077) now emits 242 of 245 words directly, up from 236. Its 120-byte frame and 15 relocation positions match retail. See [Note 3164](3164-game-byte-angle-quad-match-20261216.md) for the angle conversion and vertex layout.

## Preserving the next callback

The single boundary tested in [Note 5056](5056-game-random-target-loads-20261230.md) shortened `func_1518EB10` by 16 bytes. Adding a second boundary before the tilt calculation restored the original 1,092-byte neighbor. IDO folds both jumps. Words 122 through 127 now match the retail load schedule without intervention. The three remaining guards preserve the projected Z multiply operand order at word 54 and the masked phase spill and reload at words 116 and 119.

## Verification

- Raw comparisons preserved all 60 neighbors across regular, paired and branch compilation. Both the padded object and private ELF matched the baseline byte for byte.
- The [quad test](../../tools/tests/test_game_byte_angle_quad.py) checks slot 5, the indirect caller, limit and scale, and the three remaining guard offsets. Each stream exercised 416 combinations both directly and through the caller, covering all 244 reachable words. Native C passed 52 cases each at -O0 and -O2.
- Production Make preserved all 1,475 object hashes and the baseline ELF, map, binary and progress CSV. All 5,919 converted functions match with zero address drift. The 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
- All six removed rows modified instructions. The project has 69,718 modifying and 2,851 check-only rows. Guard-free coverage remains 5,086 of 5,919. The change affects IDO scheduling only. Assembly and the host port are unchanged.
