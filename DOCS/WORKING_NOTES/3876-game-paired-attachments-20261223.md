# Paired attachments - 2026-12-23

The case 0x3D path in func_15031A50 calls func_151BD828 at 0x15031B68 with the actor, channel 255 and context 1. This is the sole direct Game call. No aligned address literal was found. Correcting the caller's channel declaration to u8 preserved its complete object.

The constructor captures the owner identity before requesting a 300-tick record for callback 64 (func_151BDD8C). Failure stops all child creation. On success it copies the 24-byte attachment list to +0x28, then tries each of the four children independently. The first pair uses random variant 1 or 3 and the 92-byte BoundQuad1E73B0 state at +0x110. The second pair receives a 24-byte binding at +0x170. Like [the related constructor](3146-game-attachment-constructor-match-20261216.md), its 120-byte settings copy includes the first 28 bytes of the primary descriptor.

## Matching and tests

IDO emits 345 words, a 528-byte frame and 41 relocations. Of those words 237 match directly. The 108 new expected-word guards cover two payload address register choices, five s2/s3 exchanges and 101 reordered initialization instructions. A comparison of word and relocation multisets in five regions after normalizing the register choices found no missing or extra instructions. The padder rejected both an incorrect expected word and an incorrect expected relocation at every guarded position. The guard ledger now has 93,890 rows. Recovering the original compiler schedule remains open.

The retail, resolved raw C and padded MIPS routines each passed 256 cases with the retail memcpy, both directly and through the original switch. Instrumented factories checked failure paths, all child masks, all random variants, identity changes, settings, descriptor padding and copied states against an adaptation of the attachment constructor oracle. Native 32-bit tests passed 128 cases at each of -O0 and -O2 and rejected callback and scale mutations. These checks do not assess rendered effects.

## Production

Make rebuilt both files. All 1,475 object hashes, the ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only this routine changed language in the progress data. All 5,820 converted functions match with zero drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 541 original slots are accounted for. The 231 remaining assembly functions occupy 195,940 bytes with 92 frames for further review.
