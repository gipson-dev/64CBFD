# 3329. Camera command processing

The command at camera offset 0x6FC drives transition resets, waypoint projection, actor tracking and camera events. The function returns void. Two calls in `func_15122C5C` ignore the return register. Correcting the prototype left its object unchanged. Two retail calls at 0x15129130 and 0x15129348 belong to the unfinished `func_15128CB0`.

## Matching evidence

The 216-byte frame, 49 calls to 23 destinations and 87 relocation sites retain their retail positions. Bound C matches 1,223 of 1,352 words directly. The ledger checks 129 changes including four relocation sites. They cover register assignment, instruction scheduling, stack slots, delay slots and redundant spills. The padder rejects a stale instruction or binding at +0x23C. The 5,408-byte result passed ten links across five biases. The neighboring mode selector and its jump table remain intact.

Independent prediction, isolated Make and production Make agreed on ELF SHA-256 `e808df405058e9f17ef3250bb341176f61251c27cbd70a8aa885e8479d219bbb`. The comparison preserved 5,947 other functions and 189,088 protected bytes. The installed suite passed 776 tests.

## Limits

The 8,192 guest cases covered 1,333 of 1,352 words. Native 32-bit checks passed at -O0 and -O2 with mocked dependencies. When no projection wins, retail can reuse stack words at offsets 124, 128 and 132. The GNU path keeps the current focus in that case. Controlled tests cover that choice but cannot establish what arbitrary prior stack contents would do. Gameplay transitions still need observation.
