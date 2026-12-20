# Per-port repeat mask and demo branch

Tools commit `cafc3f6e` improves [Note 3550](3550-game-title-input-demo-20261220.md) by 29 net words. Compute the mask once per port and clear its bit by complement. Only demo value 1 falls through to the exit request, so copying that byte sets the request to 1. Fade arithmetic uses the stored timer and keeps the hold comparison on the local countdown.

The earlier trial with 392 matching words lost part of the exact fade section. The selected variant retains words 373 through 396 and the final 33 words. It gains 31 matches and loses two at 303 and 306. The guest test now also requires all 176 words from 124 through 299 to match. No guard rows were added to production.

The same commands as [Note 3544](3544-game-title-input-layout-20261220.md) passed 4,632 guest comparisons and all three mutation checks. Native tests passed the multi-frame checks and 196,608 timer inputs at both optimization levels. The isolated Make build preserved 59 neighbors. The linked private ELF matched the prediction and preserved 5,925 other functions and 189,088 protected bytes. Its SHA-256 was `9a6e3265526b5e28f15ff2a7115a0108b09b1241c4bf0aa42c14f554d6ed6940`.

The candidate retains the retail length, 64-byte frame, both jump tables and 19 of 21 call offsets. There are 167 differing words. Caching mode or page in locals and assigning a shared constant did not resolve the six differences at 442, 455, 460, 461, 462 and 529. Investigate the controller loop entry next. Its back edge at 300 still targets 110 instead of retail word 109. Keep the exact loop body protected.
