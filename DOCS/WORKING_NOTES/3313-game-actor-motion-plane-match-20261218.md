# 3313 — Actor movement on slopes

In `conker/src/game_83300.c`, `func_15059C84` now takes a pointer to an actor and returns void. It updates the actor's facing and slow-movement counter, handles a one-shot speed adjustment and calls `func_1505A184` to derive position offsets. It adds external offsets, applies water-state rules and, when eligible, converts three signed contact points into a 36-byte argument for `func_15049350`. The projected step retains the original horizontal travel distance. The final displacement uses the time scale.

The actor layout still has provisional types. The signed triples at 0x18C and previous speed at 0x1F4 are interpreted locally. Testing the time scale directly and repeating the horizontal squared-length expression produced the retail register allocation and 136-byte frame. All 320 words match directly. The patch ledger is unchanged. All 14 relocations matched across five paired link layouts. The other 88 routines in the object were unchanged.

Four retail callers match, including their call sites and delay slots. These are `func_150538CC`, `func_15059140`, `func_150C3230` and `func_150D13A0`. The retail calls at 0x1504F668 and 0x150554C0 are in still-different callers `func_1504CB98` and `func_1505528C`. Neither receives credit here. Both outgoing helpers are exact.

The 1,024 cases compared retail, compact and padded MIPS. They reached 317 words. Words 77, 107 and 115 follow unconditional branches and their delay slots. Native GCC i386 builds at -O0 and -O2 reproduced 86,016 bytes of expected callback arguments and actor fields. Both helpers were simulated. This does not establish gameplay behavior or 64-bit portability.

Private Make and production matched the independent ELF prediction `a407f2dbff4e8a8f0d0e76217cecfe5a95a3814dff21255835797ee8c181de26`. All 5,947 other routine slots, 1,454 other objects and 189,088 protected bytes were preserved.
