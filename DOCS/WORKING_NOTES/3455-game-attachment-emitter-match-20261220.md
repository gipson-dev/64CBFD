# Note 3455 - Bone attachment and effect spawning

## Behavior

The callback table at 0x8008BB28 references func_15190898. No direct JAL was found. The recovered routine checks the attachment timer and actor tag, transforms occupied slots through bone matrices and detaches expired children with horizontal velocity from their last displacement. It threads free slots into a circular list, chooses anchors randomly, and consumes an emission interval even if the height test or creation fails. The fallback copies the attachment record when bone data is missing.

## Matching and checks

The unguarded owner matches 219 of 449 words directly. The 392-byte frame puts motion at sp+148 and the request at sp+244. All 16 call sites and 39 branch positions, opcodes and destinations match. A volatile local pointer preserves the owner spill. The ledger checks 230 words for register allocation and scheduling, including seven relocated instruction positions. The assembled slot matches all 1,796 bytes.

A paired register analysis covered 76 blocks and 110 outgoing paths including delay slots. Eleven reordered stack access pairs were disjoint. The two remaining order changes assume the writable slot link cannot overlap the read-only setup table or float constant. This analysis assumes valid inputs and ordinary non-trapping floating point.

The unguarded owner passed 4,096 MIPS comparisons with controlled helpers, including all four retail presets and varied stack contents. A freestanding 32-bit native harness passed 1,024 cases at each of -O0 and -O2. Tools commit 512adeb7 covers creation failure, reuse, detachment and disposal. All 69 selected Windows tests passed, plus three related tests under WSL. No gameplay or hardware test was performed.

Predicted, isolated Make and production ELF SHA-256 agree at `e1ca485a8523738747c0bfe5ef4b1ff850e2728b52670435b0ce22e891805243`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. No symbol records moved.
