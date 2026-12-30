# Init audio record cleanup

[func_1000E17C](../../conker/src/init_B1B0.c#L1494) walks 12 records three times.
It invalidates positive IDs of types 1 and 3 with no runtime slot, clears
links to invalidated records at offsets 0x60 and 0x10, then dispatches
surviving IDs of those types with command 4. The native name is
`cleanAndDispatchAudioRecords`. The reset and cleanup routines now use
`struct137.link60` directly. Native builds share a single array across passes.

Holding the two type values in locals recovers the branch operand order at
+0x6C and +0x128. The comparisons at +0x64 and +0x120 still require register
adjustments. Only these four raw words changed. The function retains 21 of
23 guards, its 56-byte frame, 94 words and 15 relocations.

[Replay script](../../scripts/verify-init-audio-record-cleanup.py) checks
both call sites and runs 120 cases each on raw and fitted MIPS, covering
all 94 instructions in each stream. SDK32 tests check the 100-byte layout,
both link offsets and 16 flag combinations at -O0, -O2 and -O3 with three
negative controls. These tests do not establish 64-bit layout or gameplay.

The production rebuild preserved all 5,919 linked matches with zero drift.
The 67,108,864-byte US ROM passed the independent SHA-1 check
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
