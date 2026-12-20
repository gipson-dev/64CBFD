# Actor texture and palette update

`func_1502378C` and `func_1504A730` call `func_15061B4C` at 0x1502383C and 0x1504AD74. Both ignore the result. The caller in game_77AD0.c now uses the same void declaration as the other caller. The rebuilt caller object stayed byte-identical.

## Actor and shared state

The loop scans 25 records of 0x32C bytes from D_800CC2D0 to D_800D121C. Both the interaction state and the byte at 0x2FA must be nonzero. A ten-byte local array prevents duplicate shared texture changes. Actor type 0x4B still advances its frame timer per eligible actor. Type 0x3A only claims the update after finding a model and applying the four palette weights. The phase increments are 4, 6, 4 and 5. Type 0x54 instead applies a single fade weight.

The host loop uses the array bound because the separate end symbol need not be adjacent in a native link. The retail index table at D_8009942C provides three entries. Tests use inputs 0 through 2 or direct frame codes at least 10. Values 3 through 9 are outside the tested data domain.

## Verification

IDO emits the full 554 words. Of those, 480 match in place. The 74 guarded changes restore the 184-byte frame, register assignments, palette-loop schedule, branch offsets and frame stores. The schedule in `tools/tests/test_game_actor_visuals_15061b4c.py` derives the bytes from the compiler output independently of the patch ledger.

Run `python3 -B -m unittest tools.tests.test_game_actor_visuals_15061b4c` with the US image, production ELF, IDO, Unicorn and 32-bit GCC. Across 256 generated actor lists, the retail and raw guest routines and both native optimization levels agreed on 202,872 trace bytes. Controlled helper calls record arguments, palette weights, shared state and actor frames. Mutations to duplicate scrolling, fade increment and scan length were detected. Live visuals remain untested. The PC port still has an empty generated wrapper and was left unchanged.

The predicted, isolated Make and production ELF agree at SHA-256 `90d6d790553c8a4af9a6349bc5f4faa96098c09123acc1e46f6917d4d257ca4b`. The 88 neighboring functions, 5,922 other linked bodies, 1,454 other objects and 189,088 protected bytes stayed unchanged. The image audit accounted for four symbol metadata moves.
