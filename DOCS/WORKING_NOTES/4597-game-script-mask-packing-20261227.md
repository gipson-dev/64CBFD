# Game script mask packing

[The script mask routines](../../conker/src/game_A28B0.c#L471) now pack the four big-endian bytes from D_800D1890 through D_800D1893 using unsigned shifts. Promoting the first byte to signed int before shifting by 24 caused undefined behavior when bit 7 was set. Restoring the old signed shift in the SDK32 fixture triggered a sanitizer trap at all three optimization levels.

D_80086730 is a void callback table. The script interpreter copies four operand bytes before calling the entry. func_15076678 now has the same void signature as the other mask handlers. The reader still returns s32 and has 15 direct calls in the US image.

| Function | Operation | Opcode | Guards |
| --- | --- | --- | ---: |
| func_15076624 | setActorScriptF8Bits | 0x41 | 0 |
| func_15076678 | clearActorScriptF8Bits | 0x64 | 0 |
| func_1507A3E8 | readActorScriptWord | direct | 13 |
| func_1507A428 | writeInvertedActorScript94Mask | 0xCE | 16 |
| func_1507A47C | clearActorScript94Bits | 0xCF | 18 |
| func_1507A4D4 | setActorScript94Bits | 0xD0 | 16 |

## Verification

- Run [verify-script-masks.py](../../scripts/verify-script-masks.py) after building. It verifies all five table entries, the six linked slots, the 63 existing guard rows and the relocation bindings. Each routine passed 1,024 cases on raw MIPS and 1,024 fitted cases, checking the entire actor record and the reader result.
- The SDK32 fixture ran 4,096 words per routine at -O0, -O2 and -O3. Each build rejected a high byte shifted by 23. These checks do not exercise gameplay.
- All 210 raw functions retained their instructions and bindings. The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing duplicate recipes and pointer warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,952 guard rows remain across 934 Game, 56 Init and one Debugger function.
