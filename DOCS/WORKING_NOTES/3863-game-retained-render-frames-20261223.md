# Retained Game rendering frames

Two Game routines classified as frame candidates in the original inventory already have documented assembly restorations. They remain in the linked byte checks and assembly totals. The live caller queue now distinguishes them from unresolved review holds.

- [Billboard renderer](3562-game-billboard-renderer-restoration-20261220.md) func_150A6860 saves f20 through f23 as individual singles and has three interior targets sharing its 80-byte frame. Descriptor 14 selects this callback indirectly. No direct JAL is expected.
- [Rotation matrix](3366-game-rotation-matrix-restoration-20261219.md) func_150A7DF0 saves the return address at sp+0, saves six even single registers in a 32-byte frame and reaches 48 bytes of stack depth for each sine and cosine call. Its final matrix store occupies the return delay slot.

Across the 106 queued frames these were the only two with a single f20 store in the opening 18 words. The rotation matrix was also the only one with multiple explicit negative stack adjustments. These are screening observations. They do not establish the origin or convertibility of the remaining frames.

## Reproduction

Run from the repository root with Unicorn and the local US build.

- `python3 -B scripts/verify-assembly-inventory.py --callers` verifies all 541 slots and prints 104 remaining candidates. Both retained frames still have source instruction checks and two verified zero padding words apiece.
- `python3 -B -m unittest tools.tests.test_game_billboard_match` passes registration, layout and MIPS64 rendering checks.
- `python3 -B scripts/verify-150a7df0-matrix.py` passes 320 cases per image. Each of the five call windows runs 64 angle triples using the original delay slot and real trig functions. The test checks trig arguments and stack depth, saved registers, return PC, boundary sentinels and all 64 output bytes. It computes the expected split 16.16 matrix from observed trig returns, so it does not independently verify trig accuracy. In-memory changes to a paired stack adjustment, the final store and the f20 restore each caused the expected failure.

The historical TSV, production code, ROM and guard manifest are unchanged. No new C credit. There are still 244 assembly routines occupying 206,700 bytes, including 196 Game, 47 Init and one Debugger.
