# Game session reset loop

[resetGameSessionState](../../conker/src/game_3BA70.c#L25) now clears
D_800D9939 in the initializer of the loop that clears the two adjacent
12-byte arrays. The comma operator sequences the byte store before
initializing the loop index and runs once even if the loop is skipped.

The raw comparison of the six-function unit found instruction changes
only at 0x80 through 0x8C. Offsets 0x84, 0x88 and 0x8C now match
directly, including the two array addresses and the scalar store.
The 0x80 guard still binds the one-past-end address to D_800D9946.
Twelve word changes and two relocation-only rows remain.

Run python3 scripts/verify-session-reset.py to check the current object,
bindings, original caller, 24 guest cases and 882 access prefixes.
The native harness passed at -O0, -O2 and -O3 and rejected the shortened
counter loop at each level. Helper calls were modeled. No gameplay test
was run.

The private object, ELF and code image matched production. Targeted Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines match. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5391-private.
