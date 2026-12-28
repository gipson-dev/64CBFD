# Init packed audio state correction

[updatePackedAudioState](../../conker/src/init_B1B0.c#L563) (func_1000C530) now handles a pending request correctly while state 2 has a nonzero timer. A second state-2 request refreshes the parameters and resets the timer to 30 before the tick decrement. A different nonzero request leaves the active state and parameters in place until the timer expires. The routine clears the pending request before returning.

The previous guard at offset 0x70 was described as a commutative operand swap. It changed BEQL (0x5086000A) into BNEL (0x5486000A). That reversed the branch condition. The linked image already had retail behavior, but compiling the old source without the guard gave different results.

Reordering the unpacked fields and matching the comparison operands removes 34 of 36 guards. The only remaining edits exchange the independent mode and value ANDI instructions at offsets 0x38 and 0x3C. Both versions contain 174 words and 23 relocation sites. The compiler-only count is unchanged.

## Verification

[verify-packed-audio-state.py](../../scripts/verify-packed-audio-state.py) preprocesses the current owner, compiles it with the Make recipe and verifies the fitted object and linked ELF against the US image.

- The fresh unpatched MIPS and retail routines agreed in 2,400 cases on the returned packed state, pending request, fade flags and ordered audio helper arguments. Inputs cover four states, four requests, five timers, five tick counts, three fade levels and two flag settings.
- Native 32-bit C passed the same vectors at -O0, -O2 and -O3 with undefined behavior traps. Restoring the old inequality failed at every optimization level. Audio services were modeled. No playback or live gameplay was tested.
- The other 49 functions in the raw object stayed unchanged. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing duplicate Make recipe and unrelated IDO pointer warnings remain.
- All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Follow-up

A ledger scan for BEQ/BNE or BEQL/BNEL changes with identical register fields and displacement found three remaining rows. Review func_1511F990 at 0x13C and func_100020D0 at 0x32C and 0x528 in context. Surrounding changes may account for the inversion. These are investigation targets only.

83,604 guard rows remain across 929 Game, 56 Init and one Debugger function.
