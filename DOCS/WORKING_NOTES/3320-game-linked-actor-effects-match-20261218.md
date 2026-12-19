# 3320 — Linked actor effects

`func_1514F590` calls `func_1501175C` at 0x1514F5A4 with an actor, channel 255 and context 1. A failed parent allocation ends the operation. The 16-byte parent payload stores the actor, its ID and two child pointers. One random draw selects variant 1 or 3. A successful first child receives 92 bytes at offset 0x110. The second child is attempted even when the first fails. All six calls to five helper functions match retail.

IDO emitted all 199 instructions with a 296-byte frame. The linked raw object matched 124 positions. Two straight-line setup sequences differ in scheduling, including a store in the delay slot of the unchanged random call. The private trace compared register producers, final writers and stack byte destinations across both schedules. The 78 expected-word guards cover 75 differing linked words and three relocation-only changes. Of those 78 entries, 26 touch relocations. There are no inserted or omitted words. The padder rejected deliberately stale word and relocation inputs. Both neighboring functions stayed fixed, and all five paired link layouts passed.

The 1,024 guest scenarios reached all 199 instructions. The raw and padded objects reproduced the retail observations. Native i386 GCC at -O0 and -O2 matched all 458,752 bytes of initialized fields, helper arguments and normalized pointers with simulated helpers. Padding bytes are outside the behavioral comparison. Gameplay remains unverified.

The predicted image, isolated Make build and production ELF share SHA-256 `ac0c37382e32353fcb39e39bd02443c8d93b1c2514a23ff7b2c1b6e7ca86ace5`. Thirty-three symbol positions moved. All 5,947 other checked slots and 189,088 protected data bytes stayed unchanged. All 767 tests passed.
