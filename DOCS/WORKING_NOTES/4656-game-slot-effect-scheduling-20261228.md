# Game slot effect scheduling - 2026-12-28

[updateSlotEffect27](../../conker/src/game/generated_1104D0.c#L254) is the slot 0x27 callback func_150E3738 identified in [Note 3574](3574-game-slot-effect-update-match-20261220.md). The 472-byte frame and 566-word size hold. After binding, 508 words match directly. The guard count drops from 89 to 58.

Placing inverse after the direction components recovers sp+0x14C. The instruction still moves in the schedule but needs no stack correction. Keeping separate effect and shade samples and using the retail scale literals lets IDO allocate the secondary loop directly. The final 85 words now compare equal to US bytes before guarding. The pool check verifies D_800A1048 at ROM offset 0x245B08 (1093.0f and 1548.0f) and padding. This assumes the original read-only values.

The remaining guards cover travel stores, sound position copies around random draws, surface query arguments, direction calculations and the first loop delay slot. The separate Debugger trials for func_16000F8C still require five guards. No Debugger changes were installed.

## Verification

- The slot test compares 512 scenarios with simulated helpers, including 891 primary and 416 secondary emissions. Native -O0, -O2 and -O3 each matched 285,934 trace bytes. The timer mutation failed as intended. All 566 fitted words match and 12 neighbors are unchanged.
- Production matched the predicted objects. Two ELF symbol entries changed order without changing symbol contents. The binary and map stayed identical. All 5,919 linked functions match and the 67,108,864-byte US ROM verifies against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The ledger contains 82,392 rows across 955 routines (899 Game, 55 Init and one Debugger). The guard-free count stays at 4,964. All 132 retained assembly entries remain in place.
