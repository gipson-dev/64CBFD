# Note 3341 - Joint triangle transfer

`func_1502F3C8` supplies a referenced actor, three coordinate pointers and a joint index. The routine resolves each vertex against the first matching address range and transforms the same triangle through both matrix buffers with `func_150A7960`. It solves for two weights in XZ. Each weight must independently fall in [0, 1]. A sum greater than one is allowed. The output preserves the vertical displacement from the first pose.

## Match

The 312-byte frame and all 302 words come from C in `generated_58F80.c`. IDO emits 229 retail words directly. Resetting the vertex counter before checking range exhaustion preserves the signed comparison. The 73 expected-word guards cover register allocation, two independent instruction swaps and one commutative address addition. One swap moves the vertex-base LO16 relocation. No words are added or omitted.

All nine relocations passed seven link placements. Changing the expected instruction or relocation at +0x74 failed closed. The owner retains its jump-table binding to `jtbl_80096DF8_game`.

## Verification

The unguarded guest candidate and retail ran 2,048 cases with the retail transform helper. Coordinates and call arguments agreed. There were 430 early exits, 824 unchanged results after six calls and 794 changed results. Native 32-bit O0 and O2 replayed the translation fixtures with a simplified helper. Four controls changed the weight boundaries, completion mask and second pose. All four were detected. No live gameplay test was performed.

The sole direct caller remains byte-exact. The independent prediction, private Make and production Make agree on ELF SHA-256 `b61200e8c579f5580be1f42de4a789a24aa1736972367fd8a9fb0f08b99554de`. All 1,454 other objects, 5,947 unrelated functions and 189,088 protected data bytes stayed fixed. No address drift.

Total 5,303 / 5,526 (95.96%). Game 4,630 / 4,853 (95.40%).
