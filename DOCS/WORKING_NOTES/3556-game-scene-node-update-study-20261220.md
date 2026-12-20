# Scene node update study

Tools `04659358` reconstructs the zero-return placeholder in generated_5D2C0.c as a private void function. The only direct call found in the scanned Game range is at 0x1502C164 in generated_58F80.c. The caller ignores the return value. Its declaration still says s32 and needs an ABI check and a coordinated update before adoption.

## Behavior

The first pass handles nodes with no parent key. It sets a flag when it encounters a dependent node. The second pass starts at the current list head only when that flag is set. Each iteration saves the next link before dispatch. A missing actor, a rejected callback, an unresolved parent, a failed matrix lookup or a failed actor-state filter can remove the node.

The transform paths use an actor joint or a converted parent matrix. A local transform normalizes the basis before multiplication. Mode 4 scales its normalized basis and may apply a signed rotation. The ordinary path clears the fourth column in place and sets the bottom-right element to one. An attachment receives the selected buffer pointer before refresh. The lifetime counter saturates at zero. Removal occurs on a visit that starts at zero. A value of 0xFFFF bypasses expiry.

## Evidence

Run `python3 -B -m unittest -v tools.tests.test_game_scene_node_update_15030468` on Linux with Unicorn and the local production objects. The three tests passed.

- Raw IDO emits 416 instructions, the retail 720-byte frame and the same ordered 23 direct calls and one callback. It matches 135 instruction positions directly. The linked draft has SHA-256 `a054337404b5b3fa69c7705cd2bf20cad91dbf8ac8a24de0c95f94ad1a243f92` over 1,664 bytes.
- All 512 paired runs agreed on helper traces and node, joint and output memory. The helpers use controlled inputs and matrix stand-ins. The study checks arguments and publication order without claiming live rendering. Skipping the deferred pass, omitting the active flag, omitting timer subtraction and halving the rotation scale each caused a detectable difference.
- Execution reached 417 of 419 retail instructions and 414 of 416 draft instructions. Retail words 51 and 334 duplicate instructions already scheduled into delay slots and are bypassed by the incoming branches. The draft has corresponding duplicates at 50 and 333.
- Isolated Make and link preserved 39 neighboring functions, the caller instruction and delay slot, the predicted rest of the image and 189,088 protected bytes. The remaining 12 slot bytes are zero padding in the draft. Retail uses those positions for its epilogue.

## Next work

Compare the loop-invariant register choices and stack spills. Retail retains the source and output in s4 and s5 while the draft spills the output to sp+492. Retail passes the converted matrix at sp+424 and the draft uses sp+428. Verify native behavior and the actual helper and callback interfaces before production use. No guard rows or match credit were added. Production remains at 5,448 / 5,512 with 64 Game differences.
