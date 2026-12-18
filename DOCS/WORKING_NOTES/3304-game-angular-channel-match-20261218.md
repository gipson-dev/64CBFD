# 3304 — Angular movement and channel update

The Game owner `conker/src/game/generated_142560.c` now implements `func_1511B51C`. Its caller `func_150BF760` passes the actor at 0x150BF794. Phases 0 and 3 lock to zero and the signed extent. The other phases approach the corresponding endpoint, reverse velocity on overshoot and settle below the speed threshold. The routine wraps the angle once and preserves the other six phase bits.

The one-based channel occupies byte 0x3C. The extent occupies the halfword at 0x3E. The original big-endian word read selects a different byte on little-endian hosts. A zero-extent native case exposed spurious helper calls. Reading the selector directly on native hosts fixed the case and preserved the IDO object.

Both raw and padded objects use 174 words and an 80-byte frame. 44 words match directly. 130 guards cover register allocation, stack slots and scheduling, including 13 positions involving relocations. IDO saves f20 across the function. Retail spills the angle in f12 around the difference call instead and uses a channel argument move. The private derivation maps those two save and restore operations and the argument move, accounts for every raw word once and adjusts branch destinations to the reordered blocks. All 13 relocations agreed with the original assembly in five link layouts.

Raw and padded guest runs each passed 1,152 cases against retail with modeled helper calls. Control-flow traversal identified 172 reachable words and two unreachable duplicates at indices 105 and 119. All reachable words ran. Native GCC at -O0, -O2 and -O3 passed the same cases with undefined-behavior traps, comparing all actor bytes and helper events. This covers the routine in isolation. Gameplay remains unverified.

The 83 other owner functions, 5,947 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged. Three symbol table entries moved without address drift. Private Make and production matched the predicted ELF SHA-256 `78af8bc82c57f288811042a029e0e6eef91fc9e8af25df548a9f28aeb18fd434`.
