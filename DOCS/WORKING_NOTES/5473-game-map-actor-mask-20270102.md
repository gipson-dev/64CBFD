# Map actor mask - 2027-01-02

[dispatchMapRecordToActor](../../conker/src/game_131F30.c#L21) now reads
the actor mask as s32, matching the table declaration at allocation in
[game_30E90.c](../../conker/src/game_30E90.c#L77). Zero testing is unchanged.
The unsigned shift by 0 through 24 promotes the mask to unsigned for the
AND, including when bit 31 is set. Other units still have mixed signed and
unsigned pointer declarations. This change is local to the dispatcher.

IDO now orders the AND operands as in retail at 0x78. This was the only
changed raw instruction among 11 functions in the owner. The 110-word
body still uses 35 guards including three insertions for its 113-word slot.
The [removal screen](5471-game-radar-guard-removals-20270102.md) originally
identified this site by changing only the local. Changing only the extern
or reversing the operands with an unsigned local did not recover the word.

The [guest model](../../tools/tests/game_map_record_dispatch_15104a80_oracle.py)
passed 1,032 cases per stream and 61 caller scenarios. Five memory access
scenarios matched at all 113 paired cut points. The [native harness](../../tools/tests/game_map_record_dispatch_15104a80_native.py)
ran with the updated source fragment and a signed mask table fixture.
O0, O2 and O3 each passed 1,032 cases with strict aliasing and UBSan and
rejected nine mutations. These runs check the callback window and packet
contents. Live queue processing and gameplay were outside their scope.

The private link reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
