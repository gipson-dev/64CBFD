# Trail child stack and interpolation miss

2026-12-20 ? Tools `0b0966b8` ? Follow-up to [3501](3501-game-trail-clipping-and-opacity-20261220.md)

The dispatcher test observes executed byte, halfword, word and float stores. It clears its record at the pending-count random call so earlier stack reuse cannot satisfy the interpolation check. Both bodies write the direction at sp+220 and position at sp+236 before the first random call of each emission in the 512 paired cases.

Before allocation, the test requires writes to every request byte except alignment bytes 6?7 and fresh writes to all eight outgoing stack arguments after the final random call. It checks the 44-byte motion source on successful allocation. The candidate materializes 0x800A4AA0 at words 462 and 466, saves it at sp+128 at word 481 and reloads it at 616. Retail materializes the address in a1 at 615?616. Both supply the same argument. The fixture digest and all three native optimization runs remain unchanged.

## Negative control

Set the fraction at profile +0x84 to 2.0 in synthetic case 2. Both MIPS bodies reach emission without writing the direction vector. The test requires this failure at the first emission random call, before either body consumes the vector. It excludes the invalid case from native replay. The four sampled constructor fractions are below one. This experiment does not establish reachability in gameplay.

Keep the candidate out of production pending a review of profile writes and the supported range, especially rounding at the last segment. No production or host-port edits.
