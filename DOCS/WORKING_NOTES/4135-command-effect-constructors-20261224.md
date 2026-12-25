# Command and owner effect constructors

The unguarded count advanced to 4,397 of 5,919 (74.29%). The remaining 95,918 guard rows cover 1,522 C functions. At this denominator 43 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151D2F00 | 36 | 2 | 6 | createCommand3EFromHeader |
| func_151B1AB0 | 33 | 2 | 17 | spawnOwnerEffect15 |
| func_1518AB60 | 28 | 1 | 2 | createOwnerCommand1E |
| func_1518AADC | 33 | 1 | 10 | createOwnerCommand1D |
| func_15192920 | 33 | 2 | 17 | spawnOwnerEffect14 |
| func_15192D48 | 42 | 2 | 17 | createTimedOwnerEffect18 |

The command constructors initialize allocator-owned records. Removing volatile from local parameters and the two newly allocated command records restored the compiler schedule. The 0x1D and 0x1E constructors also needed the owner and selector stores placed earlier. Command 0x3E copies the 16-byte header and clears bit 1 at offset 0x18. Its local declaration agrees with the caller in generated_1BA1D0.

The inferred aliases in conker/include/cbfd_function_names.h preserve retail symbols. The 0x1D, 0x1E and timed effect callers include game_3F820, generated_1B7EC0 and generated_50D80. No direct C callers were found for the fixed 0x14 and 0x15 effects. Their null checks and void signatures are preserved.

Run python3 -B scripts/verify-command-effect-constructors.py for 205 raw words, 10 relocations and 15 guest cases per image. Tests cover allocation failure and success for all six functions, null owners, narrow signed and unsigned arguments, copy lengths and field values. The three bytes between the selector and float in each effect payload are unspecified and excluded from field comparisons. The guest tests model the allocators and memcpy. Run python3 -B scripts/verify-native-command-effect-constructors.py for 32-bit checks at O0, O2 and O3 with trapping undefined behavior checks and compiler builtin memcpy.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
