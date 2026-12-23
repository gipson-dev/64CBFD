# Final actor pairs in game_161520

All 65 functions in this unit now have C implementations. The Makefile compiles the primary source directly under the existing strict IEEE profile and retains the separate actor-point dispatcher profile. The custom padding rule is excluded from the plain C recipe. No GLOBAL_ASM inclusion remains. The earlier pointer/integer warning in func_15135670 remains outside these two conversions.

## Types 8 and 9

func_15138C80 calls func_1513ABB8 at 0x15138E58. The variant byte selects attached IDs 179 and 180 or 183 and 184. The corresponding detached IDs are 181 and 182 or 185 and 186. The slot is a byte. A volatile context parameter preserves repeated stack loads. The point burst follows the attachment pass and requires a usable transform. IDO emits 320 words. Twenty-two guards preserve the actor, mask and slot register assignment and save order. Eight bind motion constants to their retail addresses.

## Type 16

The same dispatcher calls func_1513B0F8 at 0x15138D44. It invokes func_151036B4 before drawing a mask, even when the transform is absent. Attached IDs are 227 and 229. Detached IDs are 228 and 230 with a Y scale of two. IDO emits 311 words. Nine guards preserve the slot and mask register assignment and save order. Eight bind motion constants. Both routines use masks 0, 1 and 2, 464-byte frames and 35 relocations. The aligned ROM scans found no pointer references.

## Verification

The private checks validated the register mappings, save sets and eight ROM literals. Stale word and relocation controls failed for each routine. Each had 256 cases through the retail dispatcher with controlled queries, random draws, allocations, copies, transforms and effects. The harness checked the part ID sequence, failed allocations and both early exits. Retail, raw and padded traces agreed across 21,736 and 21,793 words. Native 32-bit -O0 and -O2 runs reproduced those traces and rejected lifetime and pitch changes. Visible gameplay remains untested.

The old object counted three trailing zero words after the func_1513B0F8 end label in the symbol size. The new object records 1,244 bytes instead of 1,256 and keeps those 12 bytes as padding. Changing only that symbol size in the frozen object and ELF copies predicted both production files exactly. ELF SHA-256 is 6bdf28f4a7b01d4b2e9f379b3468a37ac538eeca0bc6d250ac0fbf837763dfd6. The other 1,474 objects, link map, decompressed image and 189,088 protected bytes stayed identical. Only the two language fields changed in progress data.

All 5,840 converted functions match without drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The inventory accounts for all 541 original slots. The 211 remaining assembly functions occupy 170,320 bytes with 72 frames for review.
