# Motion threshold callbacks match directly from C

Both callbacks now emit all 32 instructions with two relocations to D_800BE9A4. They have identical linked code and distinct callback entries. The native names retain the source unit suffix to distinguish the two implementations without assuming their gameplay roles.

| Function | Native name | ROM code | Callback pointer | Previous recovery |
| --- | --- | --- | --- | --- |
| func_150CC638 | updateMotionAccumulatorsF9430 | 0xF9AE8 | 0x22E880 | [527](527-game-motion-threshold-updater-match-20260929.md) |
| func_151AFC08 | updateMotionAccumulators1DCA70 | 0x1DD0B8 | 0x22E878 | [536](536-game-second-motion-threshold-update-match-20260929.md) |

Reading the signed input directly preserves its lifetime across the optional limit update. Multiplication by eight avoids shifting a negative signed value. The threshold read advances a local byte pointer to the embedded motion record at 0x128. IDO now materializes that address on all three paths and reuses it for the rate read. This removes 13 guards per function.

## Verification

Run python3 -B scripts/verify-game-motion-threshold-pair.py under WSL. It compares each fresh unguarded IDO slot against production, the ELF and retail, checks both callback pointers and requires the linked words to agree. No direct JAL to either address was found in the decompressed image.

- 2,400 guest traces per callback reached every word. They checked ordered reads and writes, the limit byte truncation, signed comparisons, shared floating delta, return value and saved registers.
- Native SDK32 UBSan tested every signed halfword in eight flag, limit and threshold combinations per callback at -O0, -O2 and -O3. All 3,145,728 cases passed.
- These checks do not exercise the dispatcher, gameplay or hardware.

Both private padded objects and the independently linked ELF matched the baseline byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,290 remaining guards cover 1,079 Game, 57 Init and one Debugger function.
