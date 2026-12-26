# Packed sprite offsets directly from C

[Note 395](395-game-packed-coordinate-callback-match-20260928.md) recorded the guarded recovery of func_1518CCA8. Its native alias is applyPackedSpriteOffsets. Treating the packed word as unsigned and extracting the low half before adding it to Y prevents signed overflow. The high half still updates X independently. All 27 instructions and both relocations match directly. Three trailing zero words remain alignment padding.

Run python3 -B scripts/verify-game-packed-sprite-offsets.py. The verifier compares freshly compiled code and relocations with the fitted object and checks the linked slot, dispatch windows and table entries against US bytes. Both func_15167E0C and func_15168870 dispatch through D_8008C9C8[9]. The 2,688 guest cases check the entire 184-byte fixture, including the actual func_151927C0 callback through D_8008D5D0[1] when Z is zero and the low selector nibble is one. A zero selector skips the follow-up. The tests cover windows of the callers and selectors zero and one. No complete parent or gameplay run.

SDK32 passed 262,144 cases and rejected two incorrect variants per profile at -O0, -O2 and -O3. The native fixture models the follow-up and covers every halfword value in each coordinate offset. The neighboring particle request builder retains its raw instructions and relative relocations. Independent padding and assembly reproduced the full fitted object.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,321 guard rows remain across 1,199 functions, including 1,140 Game, 58 Init and one Debugger function.
