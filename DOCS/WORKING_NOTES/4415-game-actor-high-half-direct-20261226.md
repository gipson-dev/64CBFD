# Actor high-half direct match

applyNegatedStateHighHalf (func_150C78E0) in generated_F4D20.c emits all 20 words and three relocations directly. This removes the seven guards in [Note 133](133-game-flag-gated-high-half-mask-match-20260926.md). Declaring the state pointer at function scope and assigning it inside the flag gate lets IDO load the mask after the global pointer. Advancing the pointer within the read recovers the retained 0x1E0 increment.

With actor flag 4 clear, the callback reads the word at state offset 0x21C, negates its high half modulo 65536 and clears the low half. Unsigned subtraction avoids signed overflow for 0x80000000. The store at actor offset 0x3C precedes func_151150BC in the call delay slot. With the flag set the callback skips both the state read and the call.

## Verification

Run python3 -B scripts/verify-game-actor-high-half.py under WSL. It compares fresh unguarded IDO output with production, the ELF and retail at ROM offset 0xF4D90. The callback pointer appears at ROM offset 0x22D8B8. No direct JAL was found in the decompressed image.

- 2,048 guest traces covered all instructions, all flag bytes, ordered memory accesses, the helper argument and preserved registers.
- Native SDK32 UBSan tested all 65,536 upper halves with both low-half extremes and both flag paths at -O0, -O2 and -O3. Each profile passed 262,144 cases.
- The neighboring func_150C7968 verifier also passed 3,584 guest traces and 262,144 native cases per profile.
- The tests model the helper boundary. They do not exercise the real helper, dispatcher or gameplay.

The private padded object and independently linked ELF matched the baseline byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,316 remaining guards cover 1,081 Game, 57 Init and one Debugger function.
