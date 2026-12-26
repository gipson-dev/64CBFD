# Attachment emitter initialization

`initializeAttachmentEmitter` (`func_1518F89C`) now emits all 17 retail words and two call relocations with a 24-byte frame. Computing the count directly from the random sample, scale and base keeps the range pointer live and recovers the call delay slots. This removes all 12 guards from [Note 119](119-game-float-record-update-match-20260926.md).

The begin-attachment table entry at 0x8008FC50 points to this callback. The owner lifecycle calls it when attachment becomes available. The RNG updates its own global seed. The callback stores the count at owner+0x30 before `func_1518F8E0` consumes pending steps.

## Verification

- `scripts/verify-attachment-emitter-init.py` checks raw IDO words and bindings and all linked Game text and data. Each image passed 448 cases with a controlled sample, direct entry and dispatch through `func_151D2F90`. The real emitter ran with child creation disabled by a zero limit.
- SDK32 C passed 432 cases at each of -O0, -O2 and -O3. Both negative controls failed as expected. The native test models the downstream emitter and checks its write survives the return. Gameplay remains untested.
- The previous object recorded a 64-byte function in the 68-byte retail slot. The last zero word is the return delay slot. The new symbol size includes that word. Before production, a byte comparison predicted exactly the change to `st_size` from 64 to 68 in the owner object and ELF. Both files matched those predictions. All other 1,474 object hashes, map, extracted binary and progress rows were unchanged.
- All 5,919 linked C functions match, the assembly audit retained 132 slots and the independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,966 of 5,246 direct matches. Across all sections 4,565 of 5,919 (77.12%) match without word guards. The other 1,354 C functions use 93,719 guard rows.
