# Game height offset direct match

[updateHeightOffsetResponse](../../conker/src/game/generated_142560.c#L501) (`func_1511617C`) now emits all 86 words directly with the seven original relocations. This removes the last 20 guards from [Note 4527](4527-game-height-offset-response-20261227.md).

Declaring the floating-point delta and signed target before the saved Y restores the 40-byte frame and leaves the snapshot at SP+0x1E. Computing the unscaled delta before updating the integer offset in place restores the floating-point register allocation in both branches. Adding the offset to the surface height in that order recovers the last four words. The subtraction still wraps before signed conversion.

## Verification

Run `python3 -B scripts/verify-height-offset-response.py` after building. It rejects any guard for this callback and checks raw IDO against the installed object, linked ELF and 344 retail bytes at 0x14362C.

- The private and production checks compare two streams with the same frame. Both cover all 86 instructions in 3,072 guest cases at three addresses with four alias settings. All 83 access prefixes agree, including private state.
- The installer selected row 51. Both caller windows passed 96 cases in total. Another 1,024 cases exercised the 54-word query with four modeled services.
- Native runs passed 2,048 cases at each of -O0, -O2 and -O3 with UBSan and canaries. All eight deliberate faults were detected. No gameplay or hardware checks ran.

Focused Make preserved the complete 84-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,542 guard rows remain across 992 Game, 57 Init and one Debugger function.
