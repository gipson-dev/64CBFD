# Game framebuffer lens schedule

[drawFramebufferLens](../../conker/src/game/generated_1F4650.c#L1581) (func_151CB110) copies a 24 by 24 pixel tile before applying the mirrored lens samples. IDO folds a jump at the start of the row copy. The center pointer and row count now use the retail registers. The routine uses 25 guards, down from 33. Six remaining rows bind the three literal pool constants.

## Verification

Run `python3 -B scripts/verify-framebuffer-lens.py` in the configured WSL environment after the US build. The [verifier](../../scripts/verify-framebuffer-lens.py) checks the live raw and assembled words, guard offsets and relocations, then compares the complete framebuffer and tile with retail.

- Each guest stream ran 54 active cases and 42 disabled cases at three strides. The test runs the original radius helper and models memcpy, checking all 24 row addresses and sizes on each active invocation.
- The native SDK32 driver uses the same lookup table and checks all 970,752 output bytes per build at -O0, -O2 and -O3.
- The callback table, dispatch instruction and literal checks remain in [the tools regression](../../tools/tests/test_game_framebuffer_lens.py). These checks cover the callback in isolation. They do not establish visual acceptance in the separately recompiled PC port.
- All 43 neighboring raw functions, the assembled object and the independently linked ELF were unchanged. Production retained 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions matched without drift. The 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
