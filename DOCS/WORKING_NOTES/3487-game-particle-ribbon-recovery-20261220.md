# Selector 7 particle ribbon recovery - 2026-12-20

Tools `a6c345b3` banks the [complete candidate and dispatcher regression](../../tools/tests/test_game_ribbon_150b4710_study.py) for `func_150B4710`. The production placeholder in `generated_E1280.c` stays unchanged. There is no new match credit.

## How the ring is drawn

The retail dispatcher at `0x15147C4C` reads selector 7 from the actor. The pointer at `0x8008A2C0` (ROM `0x22ED80`) selects this renderer. The candidate reuses the producer's 36-byte records. It names the fade counts and increments at auxiliary offsets 0x32 through 0x35 and the owner's halfword at 0x1E.

With at least two live samples and successful allocation, the forward and backward fades write opacity in that order. Both are do/while loops. The backward pass replaces overlapping values. Bit 1 of the owner flags selects the owner position as the first endpoint. Otherwise the newest sample supplies that endpoint. Each pair expands along the normalized cross product with the camera vector, with zero width on a degenerate segment. The first pair takes U from the current sample even when its opacity comes from the preceding one. At an angle wrap, the renderer copies the last two vertices before reducing their original U coordinates by 0x4000.

## Reproduction and limits

Run `python3 -B -m unittest tools.tests.test_game_ribbon_150b4710_study.RibbonStudy.test_owner` in the consumer under WSL, then run `python -B -m unittest tools.tests.test_game_ribbon_150b4710_study.RibbonStudy.test_z_dispatch` with Unicorn installed. The first test checks the linked caller and slot pointer, compiles both owners, compares neighbors, binds the compact candidate and checks its digest. The same test passed using sibling tools at `ddbdd16b` as the import root.

The second test runs retail and candidate through the original dispatcher in 256 cases. It compares helper calls and arguments, sample bytes, vertices, display lists, stack restoration and returned cursor. Helpers are simulated. Separate local MIPS checks compared ordered public stores and preserved registers. They reached 595 of 596 retail words. Word 183 is skipped by the taken branch at 181 and by the alternate likely branch at 156, whose delay slot already loads the head. Private GCC native32 runs at -O0, -O2 and -O3 passed the 256 retail fixtures and rejected five mutations. No live gameplay was tested.

## Matching handoff

The safe candidate wraps the index before taking the next record address. Reject the earlier 596-word trial that decremented a pointer before the start of the array. IDO emits a 0x120-byte frame and 595 words with 119 direct positional matches. Retail has 596 words. Start with the first pair's alpha lifetime. Retail copies a0 into v0 at word 286 for the second vertex. The candidate lacks that move. Also compare the material address setup around 51 and the backward fade exit at 107. A one-word length difference understates the remaining allocation, scheduling and stack differences. No guards were added.
