# Owner attachment trail direct match

[updateOwnerAttachmentTrail](../../conker/src/game/generated_1B8F40.c#L259)
now selects mode 3 or 2 with explicit branches when releasing the trail.
This recovers the two constant loads at 0x424 and 0x428 described in
[Note 5326](5326-game-owner-trail-scheduling-20270101.md). All 290 words
and four delta-time relocations match directly. The raw control build
differs only at those two words. The other eight functions, symbol
layout and relocation map are unchanged.

The tools test requires an empty ledger for func_1518C0B8, raw equality,
the original dispatch entry and the linked caller and callback windows.
The private replay compared 384 inputs across retail, raw, fitted and
linked code, reaching 284 of 290 words. Native 32-bit builds passed
384 cases per profile at -O0, -O2 and -O3 and rejected six mutations.
Gameplay and hardware were not tested.

The private object, ELF and code image matched production. Targeted Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines match. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5389-private.
