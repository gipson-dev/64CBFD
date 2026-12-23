# Linked actor billboards

Recovered func_150D3360 in generated_100810.c. The aligned US scan found one direct call at 0x15031B40 in func_15031A50 and no entry pointer. Case 0x5D passes the actor, slot 255 and context 1 before calling func_150D5440. The slot load at sp + 0x20F establishes the byte argument.

A missing attachment or failed owner allocation ends setup. A failed endpoint transform uses a vertical segment from zero to 500. The owner payload holds both billboard pointers and positional sound callback state. Sound 0x5B3 requires signed D_8008FD8C below 5. Sound 0x5B4 always follows, then 0x5BC requires a fresh value below 7 or a nonzero actor word at 0x318. Cleanup in func_150D4C2C cancels the same registrations.

## Shared payload layout

The factory in game_16DC80.c copies the requested byte count. The first payload starts at sp + 0x160 and covers 0x60 bytes. The second starts at sp + 0xAC and covers 0x68 bytes, including the first 12 bytes of the first descriptor at sp + 0x108. The shared structure keeps that overlap inside one object. Only a successful second allocation receives the eight extra bytes at offset 0x170. The raw IDO body matches 359 of 450 words with the retail 520-byte frame and 35 relocation bindings. The 91 guards reconcile floating register selection and independent instruction ordering. Total guards now number 95,181.

## Verification

Private tests in conker/build/asm-3913-private compared retail, raw and padded MIPS in 384 cases, 192 through the real caller. Modeled helpers exercised attachment failure, all three endpoint results, owner and billboard failures, changing sound thresholds, four random choices and variable initial stack fill. The complete copied buffers and descriptors matched across 131,368 captured bytes. Native 32-bit tests matched a 255,420-byte trace of defined fields and calls at -O0 and -O2 and caught threshold and descriptor mutations. These tests do not verify gameplay visuals or audio.

All 1,475 objects, the ELF, map and 189,088 Game data bytes stayed identical. All 5,858 converted functions match. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The audit verified 541 original slots, with 193 remaining in assembly totaling 150,440 bytes and 56 frames for further review.
