# 3326 — Camera height target

`func_15124C38` accepts a camera and an optional float output. A non-null output requests a sample. Otherwise the routine can skip an active transition, snap to the target or smooth the live camera height. Special position mode smooths even when the caller requested a sample. The offset depends on signed actor dimensions, mode and camera flags. The ground blend clamps the vertical displacement factor to [0, 1].

Both `func_15126138` and `func_15128030` preserve their exact code with the corrected prototype. The latter now passes the address of the transition height directly. The retail caller `func_1512E8E0` remains unmatched.

IDO produced 386 words with a 96-byte frame. 231 words aligned directly. The final 385-word slot uses 79 checked adjustments for scheduling, register allocation, commutative sums and branch displacements. Moving a load into a branch delay slot removes the redundant NOP at raw offset 0x4A4. Two adjustments involve relocations. All 19 relocations were checked across five pairs of links. Stale word and binding checks both failed as intended.

Retail, raw and padded guest runs agreed on 4,096 fixtures covering 373 of 385 retail words. Native -O0 and -O2 runs reproduced all 11-word records. The dimension mock restores a state with special mode clear in the guest. Native tests deliberately leave the pointer null to exercise the GCC fallback. Retail dereferences the reloaded pointer, so the test does not establish retail safety with a persistently absent state.

A separate local run connected the recovered height and blend routines across 1,536 transition fixtures at both optimization levels. Actor offsets were chosen to reproduce the original sample series. Other helpers were simulated. The dimension provider `func_1507C3E0` remains unmatched. Gameplay is unverified.

All 44 other functions in the source unit and 5,947 other checked ELF functions were preserved along with 189,088 protected bytes. The independent link, isolated Make and production Make produced ELF SHA-256 `cf6cdf287c0d594d5deacbdd88676a3a046bb961335577494315c0c9d9896276`. The regression suite passed 773 tests.
