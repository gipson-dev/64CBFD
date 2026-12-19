# Note 3417 - Six-position effects

## Behavior and reachability

An aligned pointer to func_15010A60 occurs at ROM offset 0x2278AC. No direct aligned jump or JAL was found. The function consumes no arguments and leaves no consistent return value. Its runtime trigger remains unconfirmed.

The routine visits the six positions at D_80096450. Each iteration selects a spatial leaf and takes six clock/PRNG samples in the order used by retail. It writes two angles and four scaled random values into a 24-byte payload. The flags at D_80096498 enable companions at indices 0, 2 and 5. The companion receives the same payload followed by the position and two zero floats. The owner link is attempted even if either allocation failed and can carry a null primary pointer.

## Byte comparison

IDO emits 338 words with the retail 464-byte stack frame. The Makefile binds the five floating-point literals to D_800964A0. Two expected-word entries shift the temporary XYZ copy from stack offset 164 to 160 within the free area below the owner pointer and commute the operands of the companion address addition. The two alignment words complete the 340-word slot. The descriptor buffers accommodate the downstream 124-byte and 60-byte copies.

Tools commit `eadfa742` checks 320 cases with five position masks, all eight combinations of allocation results and eight draw sequences. The unpatched and guarded MIPS versions passed with controlled helper calls. Native freestanding 32-bit GCC passed at -O0 and -O2. All 31 linked regression tests passed. Live gameplay and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `f2132a34fcd54d13f627bbfa2755492a0f1c0983238be260781705b47f49382a`. The prediction accounts for 18 reordered symbols in eight groups. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,369 / 5,513 (97.39%). Game 4,696 / 4,840 (97.02%). All 144 remaining differences are in Game with zero address drift.
