# Selected actor state reset

resetSelectedActorState (func_150747E4) now emits all 23 words and six relocations directly. This removes the ten guards from [Note 156](156-game-selected-actor-state-cleanup-match-20260926.md). Using a predecrement in the subscript preserves the original slot for the zero test and puts the decremented index in the retail register. Assigning the low byte of D_800D1580 before clearing the pointer in C lets IDO schedule the word load before the final stride shift. The linked code clears offset 0x218 before writing 0x232, exactly as retail does.

The US image contains the callback address at file offset 0x22B138. No aligned direct JAL was found. The verifier enters this function directly. Slot zero leaves the actors untouched. The nonzero tests cover the 26 declared actors. No bounds check was added for invalid script slots.

## Verification

Run [the verifier](../../scripts/verify-selected-actor-state.py) with `python3 -B scripts/verify-selected-actor-state.py` under WSL from the repository root.

- Fresh unpadded IDO output and relocations agree with production. The linked body agrees with the retail image.
- The MIPS test checked the complete ordered write trace in 486 cases, including the active actor selecting itself.
- SDK32 native builds verified the actor stride and field offsets and passed 6,912 cases each at -O0, -O2 and -O3. Skipping slot one, shifting the input byte and omitting the pointer clear failed as expected.
- The private 328-function object and independently linked ELF were byte-identical. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe and unrelated pointer warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 88,901 guard rows cover 1,057 Game, 57 Init and one Debugger function.
