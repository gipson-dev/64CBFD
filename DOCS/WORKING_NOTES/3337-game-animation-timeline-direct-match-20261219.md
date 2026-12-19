# Note 3337 - Animation timeline

The actor loop in `func_1507C22C` supplies the timeline, step, actor and mode. The node update in `func_1503F4B0` passes a null actor with mode zero. Keep the two event calls separate. A sequence change during the callback can replace the current frame, and the final event can update it again before publication to the actor.

## Direct match

The original C compiled to 285 words with 50 matching at retail offsets. Splitting the actor checks around the change flag initialization recovered the full 287 words and 241 matches. Read the actor flags before clearing the event bit. Use separate delta and frame locals and preserve the compound addition. Local declaration order places the saved frame at sp+52, flags at sp+48 and change byte at sp+47. All 287 words now match directly under the existing profile. No new guards, assembly changes or compiler flags. The padded object retains the raw instructions and 28 relocations. Seven independent link placements passed.

## Verification

A deterministic 4,096-case MIPS corpus compared the linked candidate with retail using simulated event and sequence callbacks. It exercised mode zero with actor slots 0 through 25 and null actors, disabled sequences, positive and negative rates, pause, wrap, clamp, callback sequence changes, timer decrement and actor frame publication. Event call counts were zero in 1,880 cases, one in 2,072 and two in 144. Native 32-bit O0 and O2 reproduced the 13 recorded fields per case. Four controls altered change detection, addition, flags and timer direction. These tests do not establish gameplay acceptance.

The predicted ELF included only the slot and the symbol size change from 1,140 to 1,148 bytes. Both Make builds matched SHA-256 `9fedfa47e19e61b7462403b7e5f2ed071fe8e4dcbeaa45eacec0347d78f01888`. The other 1,454 objects, 5,947 unrelated functions and 189,088 protected bytes stayed fixed. The repeat dry run planned zero compiles.

Total 5,299 / 5,526 (95.89%). Game 4,626 / 4,853 (95.32%). All 227 remaining differences are in Game with zero address drift.
