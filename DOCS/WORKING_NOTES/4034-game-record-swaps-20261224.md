# Record swap handlers match directly in C - 2026-12-24

Four handlers now emit command 0x2D directly. The first comparison saves the incoming identity for the reverse update. Typed swap fields preserve the second comparison order. The release path reads a separate source word in three handlers, while func_151B19A4 keeps its early owner read. All four use a 24-byte frame and one helper relocation.

| Function | Dispatcher | Slot | Release commands | Instructions | Guards removed |
| --- | --- | --- | --- | --- | --- |
| func_150D7068 | func_15131C2C | 9 | 0 | 43 | 11 |
| func_150F1020 | func_15131C2C | 10 | 0, 0x43 | 45 | 11 |
| func_151B19A4 | func_15149434 | 15 | 0, 0x13 | 45 | 4 |
| func_151B1FAC | func_15149434 | 17 | 0 | 43 | 11 |

## Verification

Run `python3 -B scripts/verify-identity-swaps.py` against the current sources.

- Each raw owner changed only at the former guard locations. Symbols and relocations were unchanged. All 176 relocated instructions match the ELF and retail image. The slots include three additional alignment words after func_150D7068 and two after func_151B1FAC.
- The four new handlers passed 4,096 original dispatcher cases and 12,288 native cases. The full seventeen-handler suite passed 17,408 MIPS cases and 52,224 native cases. The native builds ran three 32-bit UBSan profiles with strict aliasing disabled. The harness checks release targets and arguments with simulated returns. No gameplay session was run.
- All three private padded objects matched production. Make rebuilt all three units and both companion objects. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,344 word guards across 1,721 functions and 4,194 guard-free functions (70.90% of 5,915).
