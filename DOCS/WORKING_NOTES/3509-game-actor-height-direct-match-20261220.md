# Actor height update in dispatch slot 12

The recovered `void func_150528C8(struct127 *actor)` in game_77AD0.c replaces the zero-return stub. It selects a path or actor height, applies the signed override and ceiling, adjusts vertical motion and tilt, and updates the channel state. The helper `func_15052760` takes the original signed heading saved before movement.

## Dispatch and layout

The pointer at ROM 0x22AB04 maps to 0x80086044 in slot 12 of D_80086014. The retail parent calls through 0x1504AB2C with the actor in the delay slot. See [Note 2929](2929-game-linked-actor-position-match-20261207.md) for the shared dispatcher analysis. The parent itself is still unmatched.

The path uses four halfwords per record. The first record supplies the ceiling and the selected point follows the header. The speed byte at +0x22B and override at +0x224 are signed here. The timer view exposes a halfword at +0x12C in struct126 padding. The 32-bit build retains the existing integer pointer boundary for func_15056B08. No 64-bit portability claim is implied.

## Verification

After ordinary relocation binding, all 394 words from IDO match ROM 0x7FD78 through 0x8039F inclusive. The frame is 72 bytes. All ten calls retain their exact positions. No guard rows were added. Both compact and padded objects agree with retail. The other 57 functions in the owner were unchanged.

Run `tools.tests.test_game_actor_height_150528c8.ActorHeightStudy` with test_owner in WSL, test_guest under Unicorn and test_native in WSL. The real dispatch window exercised 510 callbacks, a disabled dispatch and a null slot. All ten helper targets were observed. The 32-bit native replay compared helper arguments, call order, actor and state bytes at -O0, -O2 and -O3. Seven mutations diverged. Helpers are simulated, including changes to velocity and heading. This does not establish gameplay or hardware behavior.

The predicted, isolated Make and production ELF hashes agree at `e05105e540a0bc99ed25cc131429578a32c77591ee849f5a97e60f8528f54172`. The comparison preserved 5,925 other named function bodies, 1,454 other objects and 189,088 protected bytes. The host port was unchanged.
