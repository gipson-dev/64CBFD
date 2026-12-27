# Scaled record effect direct match

initializeScaledRecordEffect (func_150142EC) now emits all 115 words and 13 relocation sites directly from game_40490.c. Note 2767 described the three guards at offsets 0xD0, 0xD4 and 0xDC. Separate unsigned locals for the packed inputs give the second load its retail v1 register. After saving the original owner in the packet, the routine reuses the record pointer for the factory return. This preserves the 112-byte frame and all 24 payload bytes.

## Verification

Run python3 -B scripts/verify-game-scaled-record-effect.py under WSL. It compares a fresh IDO compile with the production slot and relocations, then checks the bound code against the ELF and original ROM at 0x4179C.

- 931 guest cases per stream covered all 101 reachable words, 23 fault cases and 81 access cut pairs. The byte comparison includes the 14 unreachable words.
- 256 connected cases per stream and six empty or null dispatch executions exercised the original caller, shape helper, factory and memcpy. The allocator and zeroing hooks remain modeled.
- Native SDK32 passed 781 cases through each of two wrappers at -O0, -O2 and -O3 with LTO and UBSan. Six deliberate mutations failed as expected. The checks compare the packet, record, output, five globals and call arguments. Guest probes cover literal address aliases and faults. No gameplay claim is made.

The independent object including its 31 neighbors and the private ELF were byte-identical to the baseline. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,335 remaining guards cover 1,085 Game, 57 Init and one Debugger function.
