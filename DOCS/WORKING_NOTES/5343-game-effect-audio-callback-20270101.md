# Game effect audio callback

[submitEffectAudioContribution](../../conker/src/game/generated_1104D0.c#L140)
(func_150E33CC) returns one for a zero contribution. Otherwise it calls
func_1000E7A0 with selector 2 and the complete signed word, then returns
zero. The Init helper adds the value to D_80041F08 and increments D_80041F0C.
The registration in func_150E3414 passes the callback as argument eight of
func_1000FA64.

The [shift report](5342-relocation-aware-shift-ranking-20270101.md) exposed
the displaced call. The recovered prototype matches the Init definition.
A full-width unsigned mask leaves the bit pattern unchanged and keeps the
load in v0 until the move into a1 in the call delay slot. This is a compiler
matching technique. The normal IDO profile emits all 18 words and the
R_MIPS_26 relocation at +0x2C. All 12 guards from
[Note 092](092-game-optional-pointer-call-schedule-match-20260926.md) are gone.

## Verification

[The callback verifier](../../scripts/verify-effect-audio-callback.py) checks
the retail registration window and linked function, runs 33 guest cases per
stream with the retail Init helper and tests 11 native cases per profile at
-O0, -O2 and -O3. Negative controls narrow the value or invert the zero test.
No playback test was performed.

The private object and ELF differ from their predecessors only in this
symbol's size, which grew from 68 to 72 bytes to include the final nop.
An independent size-only prediction matched both files exactly. All 1,474
other object hashes, production map, binary and progress CSV were unchanged.
The effect literal pool check, aliases, guard count, Debugger and assembly
inventory checks passed. The linked recount is 5,919/5,919. The complete
67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
This targeted build leaves the independent clean-build audit open.
