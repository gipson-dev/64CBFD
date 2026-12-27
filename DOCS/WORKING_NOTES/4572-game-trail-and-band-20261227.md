# Game trail and band scheduling

[submitLinkedTrailAndSprite](../../conker/src/game/generated_1E73B0.c#L782) (func_151BC104) now emits 117 of 155 words directly. Fourteen of 52 guards were retired without adding any. Initializing the coordinate pointers and interleaving the trail limits with the position reads restores the floating-point constant registers. X, Y, Z and the owner identity are still read in order. The remaining guards reorder independent instructions and relocate three private pointer spills by four bytes. The 224-byte frame and all 14 bindings are unchanged.

[emitLocalizedAndBandEffects](../../conker/src/game/generated_203E20.c#L80) (func_151D69B4) now emits 94 of 146 words directly. Moving the chance and angle assignments retired six offsets and introduced one at +0x140. The 52 remaining guards preserve the complete instruction and relocation multiset. Both position samples stay on their original sides of the localized emitter call.

## Verification

- [The trail regression](../../scripts/verify-linked-trail.py) compares the current compiler output, fitted object and retail code, checks the three pointer spill pairs and rejects reordered register or memory dependencies. The MIPS model exercised 1,056 direct cases, 1,056 callback cases and 64 dispatch cases per stream. All 155 constructor words ran. The native constructor and callback passed 1,024 cases at each of -O0, -O2 and -O3. Swapping the X and Y arguments failed at each level.
- [The dual-height regression](../../scripts/verify-dual-height-effects.py) compares both sides of every remaining guard including all bindings, checks reaching definitions and compares the fitted image with retail. Raw and linked MIPS each passed 512 cases. Native C passed 1,024 cases and detected two mutations per profile.
- The guest checks cover modeled helper calls and normal public observations. They do not establish raw fault-state equality, hardware behavior or gameplay. A separate IDO compile of the previous trail source confirmed the same six pointer/integer warnings in unrelated routines.
- All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. The assembly audit retained 132 entries. All 5,919 linked functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate Make recipe warnings remain.

84,935 guard rows remain across 949 Game, 56 Init and one Debugger function. The compiler-only counts are 4,297 Game, 436 Init and 180 Debugger.
