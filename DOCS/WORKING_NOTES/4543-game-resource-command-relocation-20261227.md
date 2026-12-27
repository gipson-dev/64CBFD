# Game resource command relocation

[Both walkers](../../conker/src/game_1944C0.c#L937) now index eight-byte commands at the top of the loop and test the next signed opcode at the bottom. IDO recovers the initial repeated read and the original cursor and opcode registers without volatile loads. The command index uses an explicit three-bit shift. Multiplication by the command size produced a shorter loop.

| Function | Name | Words | Guards removed |
| --- | --- | ---: | ---: |
| func_15168E34 | rebaseUnsegmentedAddress | 8 | 0 |
| func_15168E54 | relocateResourceCommands | 45 | 9 |
| func_15168F08 | rebaseDisplayListOffsets | 31 | 18 |

The helper was already direct. Its address addition now uses unsigned arithmetic for 32-bit wraparound. The [attachment walker](990-game-attachment-walker-guarded-register-match-20261005.md) calls it for opcode 1 and for 0xDC with selector 0x0E. Bits 24 through 27 must be clear for the helper to add the resource base. The [display list walker](504-game-display-list-address-relocator-match-20260929.md) instead clears the entire high byte before adding the supplied base. Both stop at 0xDF.

The attachment walker has direct calls at 0x1502FF0C, 0x15133744 and 0x1518C9A8. An aligned Game JAL scan found no direct calls to 0x15168F08. Its indirect reachability remains open.

## Verification

- The [regression](../../scripts/verify-resource-command-relocation.py) compares raw IDO output, the installed object, the linked ELF and the retail ROM for all 84 words and the helper call relocation.
- MIPS execution passed 6,144 traces with the helper connected. Tests compared command bytes and ordered writes across all opcodes, selectors 13 through 15 and four bases. Cases include immediate and delayed termination, a trailing command, segment flags and overflow.
- Native 32-bit tests with undefined behavior checks passed 131,072 paired cases at each of -O0 and -O2, covering all opcode and selector bytes and two address patterns. Gameplay and hardware were not tested.

Focused Make preserved all 42 functions in the object, all 1,475 object hashes, ELF, map, binary and progress CSV. An existing allocator return conversion warning remains at game_1944C0.c line 391 along with duplicate Make recipe warnings. All 5,919 linked C functions match with zero drift. The audit retained 132 assembly entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,111 guard rows remain across 978 Game, 57 Init and one Debugger function. Direct matches total 4,268 Game, 435 Init and 180 Debugger.
