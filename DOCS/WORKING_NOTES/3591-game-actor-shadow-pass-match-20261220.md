# Actor shadow pass

## Interface and behavior

`Gfx *func_15186794(Gfx *dl, s32 view)` replaces the zero-return placeholder. The direct call at ROM 0x46C0C in `func_150195A0` passes the command cursor and view. The typed caller no longer casts through integers. Its rebuilt production object stayed identical.

The primary view filters 25 actors and projects shadows onto terrain and nearby entities. The pass adjusts the vertex budget, scales the viewport depth, clips geometry, and packs triangle fans into batches of up to 16 vertices. It handles failed allocations, restores the viewport after drawing and returns the original cursor if the display list exceeds its limit.

## Matching method

The ordinary IDO build emits 711 words with a 312-byte frame. After binding the two float constants to their retail addresses, 217 words already match directly. The ledger uses 497 expected-word and relocation checks. The test derives each entry from the compiled C before comparing against the ROM. It follows the actor pointer and index spills, branch-likely delays, paired geometry calls, linked actor checks, command register allocation, vertex count reload, and viewport restore. The number of entries includes relocation and literal adjustments, so it differs from the raw word mismatch count. No function length changes or additional compiler profiles were needed.

## Verification

Run `python3 -m unittest tools.tests.test_game_shadow_pass_15186794` on Linux with the US checkout built, Unicorn and 32-bit GCC. Across 272 synthetic cases the unadjusted MIPS code agrees with retail on helper events, state, viewport, return cursor and command buffers. The native builds at -O0 and -O2 agree on normalized commands and selected state. Seeds 269 through 271 exercise the linked actor split. Seed 3 detects an incorrect viewport shift. Coverage reached 700 of 711 retail instructions. Three instructions handle a negative result after an unsigned halfword load, and eight duplicate loads or moves are skipped by branch scheduling. Helpers are simulated. Live gameplay remains untested.

The adjusted object and ELF match all 2,844 bytes at ROM 0x1B3C44, SHA-256 `e4d17123ac810029af9ad831425cbd33d1d97b527af8c50cfcc9cd03db129ace`. All 31 neighboring functions stayed unchanged. Independent prediction, isolated Make and production agree at ELF SHA-256 `b4efe9d4871c14b059f2590b433d41a9a2a61a9c6a3163cd1c9226b2749b2124`. The audit preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. Production reports 5,476 / 5,510 exact and zero address drift.
