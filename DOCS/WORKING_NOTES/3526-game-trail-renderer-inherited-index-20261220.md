# Retail trail renderer and the inherited alpha index

Run `python -B tools/tests/game_effect_draw_150dd640_stack.py` with Unicorn and the local US image. Tools commit `eef4147c` checks the selector stores at 18 aligned direct calls to `func_15147A80`. Only the call at 0x150DC51C in `func_150DBD70` passes draw selector 4. The allocator copies the 28-byte request to actor +16 and stores the draw selector at +49. All six profiles returned flags 0x01 at actor +30 and empty lighting entries in both resource fixtures.

## Reproduction

The probe runs the retail constructor, actor setup, lighting wrapper, dispatcher and renderer. It supplies three active points, simulates memory helpers, allocation, resource lookup, the inner lighting helper and draw-state helpers, and checks vertex and command bytes. The 96 runs cover six profiles, two resource values, two flag settings, two lighting states and two inherited values. Flag 0x02 and the populated lighting fixture are synthetic controls.

The call at 0x15147CAC enters `func_151462C8` with a 72-byte callee frame. Its store at 0x1514646C writes the descriptor word at actor +76 to sp +32 when both tested lighting inputs are nonzero. On early return it leaves that slot alone. This is the same address as sp +152 in the 192-byte frame of `func_150DD640`, or 40 bytes below the dispatcher's stack pointer.

With flags 0x01 the first edge takes its alpha from the newest point. With flags 0x03 the load at 0x150DD83C instead takes an inherited index. With empty lighting, changing the seed from 1 to 6 changes exactly bytes 15 and 31 of the vertex buffer from 41 to 191. With the lighting fixture set to 4, both runs use alpha 131. Neither control changed the command stream.

## Remaining work

The direct calls and creation state do not establish all later flag writes. Preserve the distinction between the actor-position edge and the normal two-point edge. An arbitrary zero or head index would lose the observed behavior. Keep the inherited value explicit in a host test and check the original frame slot in any IDO reconstruction. The production placeholder remains uncredited. No gameplay acceptance or change to the 5,431 / 5,512 count is claimed.
