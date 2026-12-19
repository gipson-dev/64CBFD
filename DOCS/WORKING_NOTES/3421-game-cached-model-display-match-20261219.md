# Note 3421 - Cached model display

## Behavior and reachability

Two aligned retail JALs at ROM 0xBD4EC and 0x218AD4 correspond to func_1508FD38 and func_151EB06C. Both supply a display-list cursor and pass selector and use the returned 32-bit cursor. The first selects the regular path. The second selects the alternate path.

The routine loads asset 0xB8 on a cache miss. The regular path scales individual models and includes the linked models. The alternate path loads the projection, changes cached other-mode commands and clears the first word of combine commands through the end marker. Both paths use the current matrix buffer. The local scale declaration passes floating-point bits in the argument registers, matching the raw diagonal stores in game_D5160.c. The shared integer prototype remains unchanged.

## Byte comparison

All 336 words from ROM 0xBD5A0 through 0xBDADF match directly with the 336-byte frame. No word guards were added. Make compiled game_BC510 with the normal and existing no-unroll HUD profiles. The neighbor using the second profile and all other neighboring text and relocations remain unchanged.

Tools commit `34be2458` tests 144 combinations twice each for cache reuse, buffer selection, linked models, counts and opacity. MIPS and native 32-bit GCC at -O0 and -O2 passed all 288 calls each. Matrix helper calls were instrumented. All 35 linked regression tests passed. Live graphics and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `edbbf5313adecfad29239e11d426ceb3cf073961423145254fdf3e583ddd1413`. The prediction covers seven reordered symbols in two groups. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,373 / 5,513 (97.46%). Game 4,700 / 4,840 (97.11%). All 140 remaining differences are in Game with zero address drift.
