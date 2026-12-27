# Projectile expiry scale

[emitProjectileExpiryEffects](../../conker/src/game/generated_1EF500.c#L493) (func_151C2F48) now saves and restores the random scale at sp + 0x4C directly. Only the raw words at +0x1C and +0x5C changed. The 213-word function retains its 224-byte frame and 16 relocations. See [Note 3827](3827-game-actor-expiry-20261223.md) for callback slot zero and the optional burst.

IDO evaluates the inline floating-point draw before the integer roll. The native path explicitly draws the scale first because C leaves argument order unspecified. The remaining six manifest rows move three instructions, so row counts alone cannot measure the number of raw words at their final offsets.

## Verification

- Run `python3 -B scripts/verify-150c01dc-impact.py` to verify the spill, reload, instruction permutation, relocation bindings and complete bound US text.
- The private expiration harness called through func_151C455C. Retail, raw and padded MIPS each passed 900 cases. Mock helpers checked the random call sequence, surface arguments, packet stores, updated point, disabled callbacks and probability boundaries.
- The 32-bit GCC fixture used the current signed 16-bit lifetime and byte options. It passed 450 cases each at -O0, -O2 and -O3. All three builds rejected incorrect probability comparisons, modulus, particle counts and signed fields. Gameplay was not tested.
- The complete 19-function object, 1,475 production object hashes, ELF, map, binary and progress CSV were unchanged. The assembly audit retained 132 slots. The 67,108,864-byte US ROM matched with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe and unrelated pointer conversion warnings remain.

There are 87,857 guard rows across 1,017 Game, 57 Init and one Debugger function.
