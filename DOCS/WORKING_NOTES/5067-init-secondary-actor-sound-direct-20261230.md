# Init secondary actor sound direct match

[playSecondaryActorSound](../../conker/src/init_EB00.c#L768) (func_10010344) matches all 133 words and seven relocation sites directly. Each path copies the returned handle from v0 to v1 before storing its low halfword at actor offset 0x8C. The function returns the full handle.

A jump to the adjacent store label and an OR with zero give IDO the retail register choice at words 52 and 126. Both operations fold away. In isolated trials, the labels alone left two differences. The PC port uses separately recompiled code and needs no change.

## Verification

- [Secondary actor sound verifier](../../scripts/verify-secondary-actor-sound.py) requires an empty guard list, identical raw and fitted bytes, both register copies and stores, the linked retail slot and caller instructions.
- Retail and raw guest streams passed 1,008 cases each. Native SDK32 passed 2,560 cases each at -O0, -O2 and -O3.
- All three owner profiles matched the target directly and retained the other 53 functions. The padded object and independently linked ELF were identical.
- Production retained 1,475 object hashes, the ELF, map, binary and progress CSV. All 5,919 converted functions matched with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
