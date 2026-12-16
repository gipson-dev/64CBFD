# 3149. Depth-buffer row copy

On 2026-12-16, `func_1512E5F0` replaced the zero-return placeholder in `conker/src/game/generated_15BAA0.c`. The complete 752-byte slot at `0x1512E5F0` matches. The production recount reached **5,113 / 5,527 (92.51%)** overall and **4,440 / 4,854 (91.47%)** in Game. All 414 remaining differences are in Game, with zero address drift. Another **138** matches reach 95% at the current denominator.

## Caller and command stream

The viewport renderer `func_1510B9D0` calls this routine at `0x1510BE20` when the actor byte at `+0x8B8` is nonzero and the flags at `+0x84` include mask `0x08`. It passes the command cursor and actor pointer, takes the returned cursor and appends a pipe sync.

The routine selects an unsigned row at `+0x8BA` and a destination image at `+0x8BC`. It advances the depth image address by twice the row times the width. The first 15 commands set up the copy, load a single RGBA16 row, set the destination and scissor, draw a rectangle and synchronize. It then calls `func_1501A680` to restore the color image and `func_1501A490` with the current view and four zeros to restore the scissor. A final other-mode command precedes the return. The caller and both helpers already match.

## Verification

- IDO emitted 186 instructions with a 32-byte frame. Two zero words complete the slot. All eight relocation sites passed at five placements across 15 links of the raw object, padded object and independent assembly reference. The Makefile and word patch ledger stayed unchanged.
- The guest tests cover 112 direct cases and 24 caller cases, including disabled paths and row 65535. They run the original color helper and the original scissor helper for view 255. Other views use a simulated scissor helper. Native C tests cover 40 cases each at `-O0` and `-O2`. The tests detected all 20 instruction mutations.
- The isolated and installed suites each passed 329 tests. The tools comparison fingerprinted 11,415 previous files. Both builds matched the independent link and the complete predicted ELF. Of 552 changed bytes, 550 were code and 2 were symbol size metadata. The other 1,454 objects and all 189,088 protected data bytes stayed fixed.
- The sampled PC-port scene contains empty definitions of the routine, its caller and both helpers. Its use in the active port build remains unverified. This check did not exercise gameplay or change the port, Release artifacts or saves.

The production ELF SHA-256 is `a0a1747ec31e9e19cfd4dcf9032a52d34e52955cca0520f26f27a92913beb12f`. The private archive SHA-256 is `1b1c41853994243a39e41e26a04ae14b3b7718c112b0e322e06d3d975b04253b`.

## Next

Trace the callback binding and verify the countdown and state transitions in `func_150C73E0` in `generated_F4890.c`. It has no matching credit in these totals.
