# Game randomized record drag

[applyRandomizedRecordDrag](../../conker/src/game/generated_19A8B0.c#L1218) (`func_151707E0`) now emits all 117 instructions and 14 relocation sites directly. The callback keeps its 40-byte frame and slot 6 in the original table. Of the 117 guard rows from [Note 1421](1421-record-random-drag-guarded-byte-match-20261015.md), 104 checked unchanged words and 13 changed register allocation.

The threshold uses the same packed X velocity twice. Reconstructing it once with signed multiplication and once with an unsigned shift lets IDO assign the original registers, including the unreachable duplicate load. The fade local is reused only after the completion check. An inactive record with a full fade value of 256 stores a zero byte and continues. The two randomized drag calls still affect separate axes.

## Verification

- Run `python3 -B scripts/verify-record-random-drag.py` after building. It compares a fresh IDO compile and relocations with production and checks the bound body against the ELF and US reference at ROM offset 0x19DC90.
- Private and installed runs each covered all 116 reachable instructions in 4,032 guest cases. Word 74 is unreachable and checked statically. The suite compared 444 fault prefixes and six alias cases. Another 960 cases exercised the original table, wrapper, movement, axis scalers and random seed updates. Lifetime RNG and removal remain modeled.
- Native 32-bit tests passed 1,048,578 cases per profile at -O0 and -O2 with UBSan, including all 65,536 velocity patterns. All nine negative controls failed as intended. No hardware or gameplay test was run.
- Focused Make preserved the complete 30-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,131 guard rows remain across 1,005 Game, 57 Init and one Debugger function.
