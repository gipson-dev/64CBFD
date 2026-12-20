# Mesh bending callback

Preset 82 of `D_80088C90` begins at ROM 0x22DB28. Its primary pointer goes to record +0x38. The dispatcher invokes that callback at 0x15113EE8 and 0x15113FC0 with the record in a0. The callback updates the active vertex buffer and returns void.

In `conker/src/game/generated_142560.c`, the mesh captures its input, output, position, scale and rotation before calling `func_151196D4` when initialization is needed. The [centroid initializer](2925-game-mesh-centroid-rotation-match-20261207.md) encodes a group and original angle in each flagged vertex. This callback computes four bend pairs. It applies a Y/Z rotation, clamps the local height to one while adjusting depth, then rotates in X/Z. Unflagged vertices receive only scale and translation.

State 1056 holds a target bend and skips the player lookup. Otherwise a nearby player can select 1055 or 1056 after the four pairs are computed. This changes the next frame's bend. The compiler emits all 418 words directly with a 208-byte frame. No new compiler rules or guards were needed.

## Verification

Tools `fbed720b` adds two probes. Run `python3 -B tools/tests/game_mesh_bend_15119938_native.py /tmp/bend.bin` with IDO and 32-bit capable GCC, then `python3 -B tools/tests/game_mesh_bend_15119938_guest.py /tmp/bend.bin` with Unicorn. The native probe compares the raw relocated body and checks 336 state, buffer, player and count combinations plus two targeted cases at each of -O0 and -O2. The guest probe checks both retail dispatch fragments over 1,024 paired runs and detects a changed state reset. The helpers are simulated. These tests do not establish in-game visual acceptance.

Independent prediction, isolated Make and production ELF agree at SHA-256 `0b17a1cd1518bae4319a9d644e0c946815a8d91b2060472b7e13f8c38287cf4c`. All 83 neighboring functions, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. No host-port files changed.
