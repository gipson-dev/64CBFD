# Menu slot replacement and buffered text creation

The unguarded count advanced to 4,412 of 5,919 (74.54%). The remaining 95,821 guard rows cover 1,507 C functions. At this denominator 28 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_150B76BC | 59 | 6 | 3 | replaceMenuSlotRecord |
| func_150CFF10 | 73 | 5 | 12 | createBufferedTextRecord |

Both constructors now match from C by changing the order of independent descriptor assignments. The menu constructor initializes its screen coordinates first. Its callers select slots 1 and 2 at x positions 60 and 230. It releases an existing entry before storing the replacement, including a null result on allocation failure.

The text constructor initializes flags and kind immediately after the index. Its local wrappers request eight payload bytes. The caller in generated_203E20 requests sixteen. Each line buffer has space for the measured width and a terminator. No signatures changed.

Run python3 -B scripts/verify-menu-and-text-records.py for 132 raw words, 11 relocations and 12 cases per image. Run python3 -B scripts/verify-native-menu-and-text-records.py for 32-bit checks at O0, O2 and O3 with trapping undefined behavior checks. Both tests model the external helpers, check initialized fields and neighboring storage, and exercise allocation failure. Descriptor padding and unused fields are unspecified. Live gameplay was not tested.

The separate func_151C2AD0 motion pointer change matched in the appended probe but produced 872 bytes in its original source file against a 892-byte slot. It remains guarded and unmodified.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
