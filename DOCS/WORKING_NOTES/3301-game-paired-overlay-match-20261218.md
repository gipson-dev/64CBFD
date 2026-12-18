# 3301 — Paired actor overlays

The Game owner `conker/src/game/generated_19A8B0.c` replaces the zero-return stub for `func_1516FE1C`. Its caller `func_15074E04` passes the actor index, 180, 255 and zero. State one selects (4, 0) and preset 25. Other states split the guest address of actor + 0x14 and inherit the first preset from entry SP minus four, or caller entry SP minus 44. Both paths select preset 27 and adjustment 8 on the second pass.

IDO emits 136 words in a 296-byte frame. Sixteen checked changes remove two redundant instructions, fold the stack address, contract unused frame space, adjust the branch and schedule the signed address halves. The resulting 256-byte frame and all 134 words match retail. Three relocations agree under five link layouts. The other 29 function identities in the owner are unchanged.

Raw and padded objects each passed 1,664 direct guest cases with full instruction coverage and 416 connected caller cases. The raw frame shifts private stack writes. The padded write locations and widths agree with retail. Native GCC at -O0, -O2 and -O3 passed 832 cases per level with undefined-behavior traps. The native harness supplies the guest word and observes the narrowed factory preset. Guest-only argument home mutations remain a separate test. No native gameplay acceptance is claimed.

Private Make and production matched the predicted ELF SHA-256 `29a432e42e2b06d8b47bcf87e85c7c6d5424133b37ab6b25214c462613347f30`. The audit held 5,947 other named routines, 1,454 other objects and 189,088 protected bytes fixed. The production recount is 5,264 of 5,526 with 262 remaining and no address drift.
