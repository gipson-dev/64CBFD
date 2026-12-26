# Player sequence advance directly from C

[Note 376](376-game-sequence-state-advance-match-20260928.md) describes the original guarded recovery of func_1507F454. The native alias is advancePlayerSequence. Adding the updated byte cursor to the sequence pointer with the cursor as the left operand recovers IDO's original register order without changing the sequence data or the player state layout. All 27 words and four relocation sites match directly. Six guards were removed.

A zero sequence ID returns one without changing the cursor. Otherwise the unsigned byte cursor advances before the lookup and wraps from 255 to zero. A zero entry clears both ID and cursor and returns one. A nonzero entry keeps the updated cursor and returns zero.

Run python3 -B scripts/verify-game-player-sequence.py in WSL after linking. The verifier compares the raw compiler output and relocations with the fitted object and checks the linked function and eight-word caller window against the ROM. The window at 0x1507F9D8 saves and restores the state pointer and branches to 0x1507FABC for a continuing sequence.

The 4,608 guest cases covered every instruction and cursor value with synthetic sequence tables. Native SDK32 tests exercised all byte IDs and cursors with both terminator and live entries for 131,072 cases per profile at -O0, -O2 and -O3. Removing the increment or the ID reset failed the corresponding controls. No full parent or gameplay run.

Independent padding and assembly reproduced the original object exactly. All 15 neighbors retained their raw words and relocations. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly retention audit passed for 132 slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,430 guard rows remain across 1,206 functions, including 1,145 Game, 59 Init and two Debugger routines.
