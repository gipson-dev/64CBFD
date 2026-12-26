# Init sound handle lookup directly from C

[Note 647](647-init-handle-record-lookup-match-20261001.md) documented the guarded lookup. func_1000FEF0 now has the native alias findSoundHandleSlot. Both calls at 0x10010B1C and 0x10010B78 pass an actor sound handle, its owner and that owner's unique ID. The caller marks a returned record disabled and skips a missing record.

An indexed loop with the handle key assigned inside the loop and the early !handle check reproduces the retail register allocation. The existing no-unroll profile emits all 40 words and four relocations directly. The other 53 functions retained their raw bytes and relocation sites under both profiles.

Run `python3 -B scripts/verify-init-sound-handle.py` under WSL. It compares the raw slot, fitted object, linked code, retail bytes and both caller instructions with delay slots. The linked MIPS search passed 2,500 cases and the SDK32 search passed the same cases at -O0, -O2 and -O3. Tests cover zero and high-bit handles, nonpositive counts, owner and ID mismatches, disabled entries and first-match selection among duplicates. The calls were checked statically. No gameplay or audio playback test was performed.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe and unrelated compiler warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,055 guard rows remain across 1,182 functions, including 1,124 Game, 57 Init and one Debugger function.
