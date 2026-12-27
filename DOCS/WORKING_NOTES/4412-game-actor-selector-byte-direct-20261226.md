# Actor selector byte direct match

readActorSelectorByte (func_150849CC) emits all 19 words directly from generated_AEB40.c. Moving the zero default into the explicit fallback else branch recovers the branch and both distances described in Note 157. Three guards are removed. The primary byte at 0x1C9 takes precedence over 0x2C8. Both are one-based and two zeros select the first entry.

## Verification

Run python3 -B scripts/verify-game-actor-selector-byte.py under WSL. It checks the fresh compiler slot against production, the ELF and retail at ROM offset 0xB1E7C. It also checks the four JAL sites and delay slots at 0x1502CAC0, 0x1502CD88, 0x15186AB0 and 0x15189644.

- 1,536 guest traces reached 18 words. The duplicate fallback load is included in the byte comparison. With a nonzero primary the fallback was unmapped. Null, separate and table-overlapping index outputs verified the store before lookup.
- Native SDK32 with UBSan tested all 65,536 primary and fallback byte pairs with and without the optional index at -O0, -O2 and -O3. These tests exercise the lookup independently of gameplay.
- Private point descriptor probes did not recover the smaller frame with the compatible helper signature. The declaration remains unchanged.

The independent object including its 30 neighbors and the private ELF were byte-identical to the baseline. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,332 remaining guards cover 1,084 Game, 57 Init and one Debugger function.
