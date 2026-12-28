# Game scene display list cursor

[relocateSceneDisplayListAddresses](../../conker/src/game_30E90.c#L511) (func_15004CE0) now emits the cursor addition at +0x54 directly. The unsigned index advances by one eight-byte command per iteration. Adding its shifted byte offset directly to the command pointer keeps the full host pointer width and produces retail's operand order. The asset base remains a 32-bit guest value.

The sole direct call at 0x150041FC in func_150039E0 processes unshared scene records. The opening opcode is read twice on a nonempty list. Opcode 0xDF ends the scan. Only 0xDC commands with index 14 and a payload below 0x80000000 receive the base.

## Verification

- [verify-scene-display-list.py](../../scripts/verify-scene-display-list.py) checks a fresh IDO build, the nine remaining register and comparison guards from [Note 373](373-game-display-list-address-relocator-match-20260928.md), the fitted object, linked ELF and US image. Raw and linked code each passed 256 MIPS cases. The isolated routine passed 256 native cases per profile on both 32-bit and 64-bit GCC at -O0, -O2 and -O3 with undefined behavior traps. Each rejected an inclusive address threshold. Live gameplay remains untested.
- All 1,475 object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Make still warns about duplicate recipes. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,942 guard rows remain across 933 Game, 56 Init and one Debugger function.
