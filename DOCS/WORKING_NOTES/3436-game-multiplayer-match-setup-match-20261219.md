# Note 3436 - Multiplayer match setup

## Behavior and reachability

func_151E4314 calls func_151E2834 at ROM 0x211874 without using a return value. The menu also stores its address in D_800E0A88. The alternate CBFD-Recompiled source helped identify the setup sequence. Retail uses signed byte loads for character assignments and halfword accesses for the scene and rule masks.

The routine applies the selected match rules, builds the active player mask, assigns characters and teams and submits command 6 with the scene and player mask. When compaction is enabled and the prefix length n is positive, destination i runs from n through 15 minus n. Source i + n therefore starts at 2n and ends at 15. For n at least 8 the loop does no work. Each copy reads a later slot before overwriting an earlier one.

## Byte comparison

The former 12-byte stub now occupies all 548 words from ROM 0x20FCE4 through 0x210573. The raw 80-byte-frame C build matches 475 positions. The patch ledger checks 73 positions and 21 relocation bindings. Of those 73 words, 53 adjust register allocation or operand order, 16 select retail's advancing destination pointer and shared source index in the copy loop, two schedule the next roster load around the third slot branch, and two use stack offset 0x24 instead of 0x20 for the character pointer. The adjusted function matches all 2,192 bytes. All 41,648 other text bytes and their relocations are unchanged.

## Verification

Raw and adjusted MIPS each agreed with retail on 2,048 simulated cases, including offsets 0 through 16 and both compaction states. Native GCC -O0 and -O2 each passed 2,048 fixture comparisons. Tools commit 75a0cbe4 adds 544 linked cases with independent slice copies, controller assignments and launch mask checks. All 50 regression tests passed. Helpers were simulated. Live multiplayer, rendering, audio and hardware remain untested.

The independent prediction accounted for three rotations of three ELF symbol records. The predicted, isolated Make and production ELF SHA-256 is `4a999a9bf2697711aad3a6985d6006bf9d0e221e163ac336732a3e46ba3f9ef4`. Checks preserved 5,925 other named functions, 189,088 protected bytes and the other 1,454 objects.

Total 5,388 / 5,513 (97.73%). Game 4,715 / 4,840 (97.42%). All 125 remaining differences are in Game.
