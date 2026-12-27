# Packed actor fields direct match

writePackedActorFields (func_15079F6C) now emits 20 words and ten relocation sites directly from game_A28B0.c. Note 18 described the two register guards at offsets 0x14 and 0x20. Narrowing the low byte in a separate assignment before packing keeps it in t6. Both guards are removed.

The routine takes no arguments. It packs D_800D1890 and D_800D1891 into the halfword at actor offset 0x224, then stores the next two bytes at 0x22B and 0x226 in that order. The original table entry at ROM offset 0x22B4FC holds the function address.

## Verification

Run python3 -B scripts/verify-game-packed-actor-fields.py under WSL. It checks a fresh Make-profile compile against the production slot and relocations, binds the raw code and compares all 80 bytes with the ELF and original ROM at 0xA741C.

- 256 guest cases covered all 20 instructions and checked the exact ten-access trace, including three reads of the actor pointer.
- The SDK32 test used the actual struct127 layout and checked all 65,536 high and low byte pairs with neighboring byte canaries at each of -O0, -O2 and -O3 under UBSan.
- The tests cover the writer in isolation. They do not exercise the full dispatcher or gameplay.
- All 11 IDO warnings matched the predecessor after normalizing source paths and line numbers.

The independent object including its 210 neighbors and the private ELF were byte-identical to the baseline. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,338 remaining guards cover 1,086 Game, 57 Init and one Debugger function.
