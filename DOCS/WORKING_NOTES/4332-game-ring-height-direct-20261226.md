# Ring height response directly from C

[Note 1158](1158-game-record-height-response-match-20261009.md) recovered func_15148BA4 with three guards. Its native alias is updateRingHeightResponse. Declaring the records before the payload recovers the payload spill and reload at SP+0x50. Indexing through the neighboring routine's RingRecords array type recovers the operand order of the snapshot address addition. All 143 instructions and seven relocation sites match directly. The other ten raw functions retain their instructions and relative relocations. Independent padding and assembly reproduce the complete fitted object.

Run python3 -B scripts/verify-game-ring-height.py after linking. The verifier compares the linked callback against retail and reuses the earlier unguarded body as a third execution path. It checks ring traversal, selector dispatch, stack snapshots, faults, aliases and the connected timer and payload dispatcher. The 32-bit native fixture uses the installed source for defined inputs. The height query is stubbed. No live gameplay test.

Retail snapshots XYZ when flags & 7 is nonzero and checks for a response under flags & 0x17. Bit 0x10 alone can read an uninitialized snapshot. The guest tests exercise prior stack values. This case remains outside the native C guarantee.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,421 guard rows remain across 1,203 functions, including 1,142 Game, 59 Init and two Debugger routines.
