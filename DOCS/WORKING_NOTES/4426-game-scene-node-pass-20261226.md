# Scene node pass

renderSceneNodePass (func_15030E08) now emits all 99 words and five relocations directly under the existing IDO profile. Removing 100 guard rows includes the former omitted word.

The view selects an exclusion bit. IDO can use the low five bits of the shift count directly through MIPS SLLV. An explicit mask on that path changed scheduling across the function. Sharing NODE_LIST_BIT with the renderer keeps the mask on portable builds, where negative or oversized shifts would be undefined. The providers still receive the full signed view. The renderer itself retains five guards.

## Verification

Run `python3 -B scripts/verify-scene-node-pass.py` from the repository root under WSL. The [verifier](../../scripts/verify-scene-node-pass.py) compares fresh compiler output, the production object, the linked slot and retail bytes. It checks the three calls at 0x1502BCE4, 0x1502BD04 and 0x1502BD20.

- 1,725 guest cases visited 97 word positions. Native SDK32 ran 1,501 cases per profile at -O0, -O2 and -O3 with undefined behavior traps. The other 224 cases alias actor and node storage and run only on the guest. Deliberately narrowing the shift mask and passing mode instead of view both failed as expected.
- The private 40-function object and independently linked ELF matched byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 90,011 guard rows cover 1,073 Game, 57 Init and one Debugger function.
