# Scene display list relocation matches directly - 2027-01-02

[relocateSceneDisplayListAddresses](../../conker/src/game_30E90.c#L523)
(func_15004CE0) now emits all 27 words directly under the existing
IDO profile. The following word is slot alignment. All nine guards
were removed.

The indexed command lookup in func_15168F08 provided the source pattern.
Both the loop body and its continuation test use an unsigned index
shifted by three before adding the byte pointer. The signed opcode,
selector byte and unsigned address are fields of an eight-byte command.
Only addresses below 0x80000000 in DC commands with selector 14 are
relocated. The addition retains unsigned 32-bit wraparound.

Run `python3 -B scripts/verify-scene-display-list.py` after building.
It requires zero guards and compares raw, fitted, linked and retail
bytes. Each of the 256 raw and 256 linked MIPS cases checks the
opening opcode read count and final memory. The first opcode is read
once for an empty list and twice otherwise. Each 32-bit and 64-bit GCC
profile at -O0, -O2 and -O3 passed 256 cases and rejected a mutation
that included the threshold.

The other eight raw functions and literal pool were unchanged. The
fitted object, private link and production build matched the original
bytes after normalizing private map paths. All 1,502 tracked objects
retained their hashes. All 5,919 linked functions matched. The US ROM
matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
