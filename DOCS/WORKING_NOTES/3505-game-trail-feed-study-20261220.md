# Trail feed and paired emitters

2026-12-20 ? Production base `835c3bda` ? Tools `0410bf44`

## Dispatch and state

The second timer table starts at 0x8008A23C. Selector 12 reads 0x15199C34 at 0x8008A26C (ROM 0x22ED2C). The caller at 0x15147740 reads actor byte 0x30 and expires an invalid attachment on a zero return. This callback feeds the ring processed by [action zero](3504-game-trail-update-guarded-match-20261220.md).

The candidate transforms four local positions when a matrix is present. The fallback uses a forward vector and raises the source position by 33. The sampler interpolates two positions, integrates new 40-byte records and evicts the oldest point on cursor collision. Two independent accumulators drive burst and sprite requests. Each consumes one unit even if its basis helper fails. The signed byte timer advances an optional counter after 60 ticks. A separate countdown can emit a player-specific event.

## Reproduction

Run `python3 -B -m unittest tools.tests.test_game_trail_feed_15199c34_study.TrailFeedStudy.test_owner` in WSL, then run the same class's `test_z_dispatch` with Unicorn installed.

The first version was 845 words with a 616-byte frame. Giving the interpolated steps separate lifetimes and adjusting the request layouts recovered 860 words with a 688-byte frame. An earlier variant disturbed the later view strip and was discarded. All 68 neighbors in the selected full owner retain their code and relative relocations. IDO matches 336 words directly after binding. All 30 calls have the same targets in order. The fallback vector and point integration calls are one and two words early respectively. The other 28 positions match.

All 512 pairs passed through the retail dispatcher with distinct stack patterns and volatile register clobbering. The test compares the defined packet fields, helper sequence, owner, profile, ring, guard bytes and counter. Independent checks cover the attachment gate, ring occupancy, timer rollover, event mask, duration and cooldown. Services are simulated.

The candidate remains in tools. Next compare the 524 differing words, check packet readers and native fixtures, then qualify the padded owner and whole image before production credit.
