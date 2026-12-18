# 3308 — Linked actor contact

In `conker/src/game_77AD0.c`, `func_15054F74` calls `func_15052F9C` at 0x1505501C with height 50 and no forced contact. The helper skips contact unless the linked actor is falling below the scaled threshold or the caller forces the interaction. In state 0x20 it stops vertical movement and copies heading. Actor 0x48 with node type 0x7A triggers two effects and a final callback.

IDO produced 183 words with a 72-byte frame. The 43 expected-word guards account for temporary register allocation, independent store scheduling and branch offsets. Moving the run flag clear before the branch frees its delay slot for the duplicate immunity load. All 184 padded words and 14 relocations matched. Five link layouts agreed with independently assembled retail code.

The 1,024 guest cases covered all 184 instructions. Raw code matched memory at callbacks and return, call arguments and the write multiset. Adjusted code matched write order too. GCC at -O0 and -O2 matched the state and callback sequence using low-address fixture data for the 32-bit node return. This does not verify arbitrary 64-bit addresses or gameplay.

Private and production Make reproduced the predicted ELF SHA-256 `d479f8d25c1096ea43317f7d2fe9d38276e2968ae52c524a74254da68b19ba10`. All 5,947 other named routines, 1,454 other objects and 189,088 protected data bytes stayed unchanged.
