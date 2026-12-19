# Note 3405 - Attached actor state

## Dispatch and behavior

The sole aligned entry pointer is at ROM 0x22AB44, slot 28 of D_80086014. In `func_1504A730`, the window at 0x1504AB10 indexes the table by interaction state, checks the callback and passes the actor in a0. The separate dispatcher `func_15022998` permits only indices 27 and 4.

The callback checks a one-based owner index and both animation pointers. Type 0x41 uses a separate timer and removal path. Types 0x1D, 0x6E and 0x2F validate their owner, choose animation and effect IDs and update two latches. The first effect starts on frames [6, 11) and stops at frame 11 or on leaving the trigger state. The second depends on owner state 0x10A, timer, player flags and controller input.

## Direct match

IDO emits all 312 words at ROM [0x81F44, 0x82424) from C with an 80-byte frame. The last mismatch was a signed halfword load at player offset 0x8A. A local unsigned read preserves the retail LHU and leaves the shared field declaration intact. No word guards changed. Other text and relocations in the 47,152-byte owner were preserved.

Tools commit `13f556ae` exercises the production callback through the retail dispatch window. All 4,096 cases passed against an independent model, including each of the nine helper calls. Native 32-bit GCC at -O0 and -O2 passed the same cases. Helpers were controlled and did not simulate the full game. Live gameplay and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `ce51390af4c7d5697a77cd07f874a6ee8e2c37bfe7d85772aa260bbc0d87e9e4`. No symbol reordering occurred. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,357 / 5,513 (97.17%). Game 4,684 / 4,840 (96.78%). All 156 remaining differences are in Game with zero address drift.
