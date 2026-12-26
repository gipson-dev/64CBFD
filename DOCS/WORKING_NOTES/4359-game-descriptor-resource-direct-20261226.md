# Descriptor resource constructor directly from C

[Note 2785](2785-game-descriptor-resource-constructor-byte-match-20261130.md) documented the eight-argument interface of func_15157010. The native alias is createDescriptorResource. The constructor allocates the node, copies the descriptor, initializes the attachment and matrices and optionally allocates per-view buffers.

Using indexed loops over the pointer slots at node+0x104 lets IDO schedule both index initializations before setting the cursor. The first loop clears exactly four entries. The second retains the signed inclusive bound and reloads D_80082FA0 after each buffer callback. This preserves the original behavior if a callback changes the active view count.

All four former guards are gone. The unpadded compiler output matches all 109 words and ten relocations, including the original 64-byte frame. All 25 other functions retained their bytes and relative relocations.

## Verification

Run `python3 -B scripts/verify-game-descriptor-resource.py` from the configured Linux checkout after linking finishes. The script reads the current ELF and uses the Note 2785 provider models.

- The object bound with live symbols and the linked ELF both match 436 prepared image bytes at 0x1844C0.
- All 2,186 guest cases passed and reached all 109 words. The five original call windows ran three cases each. Five additional cases exercised the complete wrapper at 0x15157898. The other enclosing callers were checked only at the call boundary.
- Native 32-bit tests passed 2,059 finite, disjoint cases each at -O0, -O2 and -O3. Eight negative controls failed as expected, including clearing three slots and excluding the last view. The guest tests separately cover aliasing and exceptional values. No live gameplay or hardware test.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings and six pointer diagnostics in neighboring routines remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,075 guard rows remain across 1,185 functions, including 1,126 Game, 58 Init and one Debugger function.
