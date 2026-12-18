# 3307 — Actor response and countdown

The Game owner `conker/src/game_77AD0.c` now implements `void func_15054F74(struct127 *actor)`. Its caller `func_15052590` passes the actor at 0x15052728 and ignores the return value. The old commented draft supplied a constant instead of the Z coordinate to `func_1508B20C`. It also tied the timer decrement to the sound event. Retail decrements whenever the timer exceeds the tick count and plays sound 0x3A1 only when the remaining interval crosses below 120.

Actor 12 checks the linked actor and selects a response. The helper `func_15052F9C` remains a placeholder. For actor 0x4B, projection uses a reversed heading and distance 500. The high and low halves contain projected X and Z values. The signed heading difference is divided by three before the facing angle is updated.

The raw compiler emits 186 words with an 88-byte frame. A register mapping, instruction permutation and 58 guards cover the compiler differences. The branch after the scale stores restores the return address in the delay slot, duplicating the epilogue load. All 187 retail words and 20 relocations agree in five link layouts.

Raw and adjusted simulations each matched 1,280 cases against retail, including helper arguments and actor writes. They reached 186 of 187 words. Index 62 duplicates the delay-slot constant and is bypassed by the branch to index 63. Native GCC at -O0, -O2 and -O3 reproduced all 812 actor bytes and helper events in a fixed-width layout fixture. Helpers were modeled. Gameplay and host pointer integration remain unverified.

Private Make and production matched the predicted ELF SHA-256 `14262790785e520712fad3e95a78e1147197c9590aa9d44ac058967e2c511f4b`. The private linker map was retired during cleanup and regenerated from pinned inputs for comparison. The other 57 owner functions, 5,947 named neighbors, 1,454 other objects and 189,088 protected bytes were unchanged. No symbol table entries moved.
