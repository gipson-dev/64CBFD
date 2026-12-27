# Game amplitude terminal effects

[updateAmplitudeAndEmitTerminalEffects](../../conker/src/game/generated_E5E90.c#L55) (func_150B89E0) now compiles directly to the 345 retail words with all 26 relocation sites intact. This removes all 100 guards recorded in [Note 2543](2543-game-amplitude-terminal-callback-guarded-byte-match-20261118.md).

## Source recovery

The third random word is consumed in the factory arguments before the allocation result is stored. The pointer is last read by the extra-data copy, before the sound draw. A union expresses these non-overlapping lifetimes without reading through another member. Together with the first two draws' declaration order this restores the 400-byte frame and the retail stack locations. The spray initialization and submission share a scope so IDO schedules the position loads and descriptor stores together. Writing the scale first in the middle branch recovers the final multiply operand order.

## Verification

Run `python3 -B scripts/verify-amplitude-terminal-effects.py` from the repository root after building. The test checks the table pointer, absence of guards, raw object bytes and relocations, then independently compares the bound compiler output and linked ELF with the US reference. The connected factory test uses the current linked stream in place of the historical normalized stream.

- Both private and installed checks passed 2,304 guest cases. The 344 reachable words ran. The duplicate load at word 259 also matches statically.
- The complete first dispatcher passed 1,152 cases. The second caller's dispatch and early-return paths passed 96 cases. The connected wrapper and memcpy passed 128 cases with allocation, setup, release and spray modeled.
- Native 32-bit builds passed 288 cases each at -O0, -O2 and -O3. Twelve mutations failed at -O2. Guest checks include all eight extra bytes. Native checks compare only the four initialized bytes of that copy.
- The eight-function object was identical. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Duplicate Make recipe warnings remain. No gameplay was tested.
- All 5,919 linked C functions match without drift. The audit retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,676 guard rows remain across 1,015 Game, 57 Init and one Debugger function.
