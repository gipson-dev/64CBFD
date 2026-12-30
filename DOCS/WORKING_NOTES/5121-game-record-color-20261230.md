# Actor descriptor color bytes

[spawnActorFromDispatchRecord](../../conker/src/game_40490.c#L255)
(`func_150130B4`) is a callback for the record dispatcher at 0x15013000.
It reads the low three bytes of the word at record offset 0x18 into the
descriptor in order. The high byte selects the parameter and model.
Making each byte mask explicit preserves the byte stores and lets IDO
allocate the later integer temporaries closer to retail.

The 405-word compiler output still needs 141 guard rows, including one
stall insertion, to reproduce the 406-word slot at US ROM offset 0x40564.
The previous source required 211 rows. Changing the local behavior
lookup to use a separate pointer increased differences and was discarded.

Run `python3 -B scripts/verify-record-actor-spawn.py` on Linux with a
built US checkout and 32-bit GCC. The script recompiles the owner using
the Make recipe and checks the whole padded object, ELF slot and ROM.
It uses the compiler's own 19-entry jump table for raw MIPS replay.
Both raw and retail code passed 1,433 cases against the independent model.
A separate pre-install run also tested the previous raw function.

The native replay ran 1,337 cases through both the direct call and the
dispatcher at -O0, -O2 and -O3, for 8,022 executions. All seven negative
controls failed as expected, including the incorrect color shift.
Native comparisons cover initialized fields. The MIPS replay also checks
the observed extra bytes. Helper calls are simulated and live gameplay
and hardware remain untested.

The production rebuild preserved all 1,475 object hashes, ELF, binary,
map and progress CSV. All 5,919 converted functions matched without drift.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
