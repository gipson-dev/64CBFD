# Game actor texture and palette updates

In func_15061B4C, keeping the initial actor assignment on the do-loop
line restores IDO's ordering of three address instructions at 0x5C,
0x60 and 0x64. Explicit branches for the frame toggle on actor 0x42
restore the loads of 12 and 21 at 0x788 and 0x790. The scan still
visits the same 25 actor slots.

The raw object now matches 549 of 554 words. Five guards remain.
One exchanges the operands of an addition at 0x380. The other four
schedule the model check, palette rate copy and phase address setup
at 0x3B0 through 0x3C0. The raw and fitted function each contain
56 relocations. Only the rate and phase bindings move.

The tools regression checks the two caller sites and compares 256
retail and raw traces with native builds at -O0, -O2 and -O3. Three
mutations change the trace. Reversing the five newly matched words
recovered the previous bound hash before the fixture was updated.
Helpers were modeled. No gameplay test was run.

The private object, ELF and code image matched production. Targeted Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines match. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5388-private.
