# 3061. Viewport renderer and light selection

The production build now matches all 356 words of [`func_1510B9D0`](../../conker/src/game/generated_138520.c#L233) at `0x1510B9D0..0x1510BF60`. The function was already in C. This adds one exact match and leaves the converted count unchanged.

The linked image has **5,023 / 5,527 (90.88%)** exact C functions. Game has **4,350 / 4,854 (89.62%)**. Init remains 492/492 and Debugger 181/181. All 504 remaining differences are in Game. There is zero address drift. Reaching 5,251 exact functions requires 228 more matches.

## Why the frame matters

The original `func_15019464` passes the display-list cursor and a signed 16-bit view index. The renderer calls `func_1515D914` at `0x1510BCA4`. With a directional light first, the selector uses a distance from a stack word 132 bytes below its entry stack pointer. The previous renderer reserved 184 bytes. Retail reserves 152. The selector therefore read the word at the renderer's incoming stack pointer minus `0x13C` in place of the one at minus `0x11C`.

Before editing, the [Note 986 witness](986-game-light-selector-candidate-fitting-and-connected-frame-witness-20261005.md) reproduced the divergence. The restored caller and original caller now agree on the seed, cursor and visible memory in all 12 connected cases across three compiler profiles. The regression test also shifts the frame back by 32 bytes while preserving the argument locations. Reversing the two seeds swaps the directional-first result between one and three selected lights, moving the cursor by 16 bytes. The positional-first control still agrees.

## C and data layout

- The former body used 347 words plus nine padding words. Removing the temporary spills, using the original switch and indexing the `0x9A0`-byte actor records restored the frame and instruction order under the existing IDO `-O2 -g3 -mips2 -o32` profile.
- The later effect uses the actor pointer captured before callbacks. The light position uses the current table after callbacks, with three floating-point coordinates truncated to signed integers. The native shift masks the count to the low five bits, as the guest variable shift does.
- The repeated test of `D_800BEAAA` is deliberate. Retail retests the same register on its zero path. Both versions reach 342 words. The 14 words at `[0x1510BE60, 0x1510BE98)` include an unreachable call to `func_150A50C0`.
- The raw C body and the independently assembled original agree on all 356 words and 100 relocations after naming the table. Two checks at `+0x168` and `+0x170` bind `.rodata` to `jtbl_800A2C2C` with identical instruction words. The standalone link verifies all 35 entries, including defaults.
- The table moves the next local constant by `0x8C`. The third check, at `func_1510C8A8 + 0x64`, removes that addend while binding the scale to `D_800A2CC0`. Both padding paths preserve all 13 neighboring functions. All 56,510 earlier guard rows remain intact. Six stale instruction or binding inputs were rejected.

## Checks and limits

| Check | Result |
| --- | --- |
| Object and link | 20 GNU links over five layouts, 100 relocation sites checked, all 20 outgoing call sites verified |
| Renderer | 5,379 paired cases including 96 connected cases, plus 4 invalid-prefix pairs and 4,608 native cases |
| Viewport helper | 97 paired cases, 3 invalid-prefix pairs and 65,600 native cases |
| Selector experiment | 17,410 pairs per profile across three profiles, 192 native cases, 168 distance pairs and 12 connected cases |
| Production Make | One compilation, unchanged profile and Makefile, 1,454 other objects identical, zero pending compilations |
| Full ELF | Private Make, original assembly substitution, independent prediction and production agree. Seven deliberately altered images were rejected |
| Image changes | 1208 bytes inside the renderer and 1 symbol-size byte. All 5,947 other named functions and 189,088 protected bytes across 720 owners remain unchanged |

The renderer and focused selector checks passed in the embedded tools checkout and an isolated tools copy. The full selector suite and the separate viewport helper suite ran in the embedded checkout. Both shared tools checks passed. The standalone tools checkout retained its local changes.

These tests cover guest behavior and native fixtures. No pixel or hardware acceptance is claimed. The sampled PC-port output still has empty stubs for the dispatcher, renderer and selector. Its active build provenance was not established. No port files, Release artifacts or saves changed.

## Next selector work

All three providers used by the original selector now match, including [the light packet builder](3060-game-light-packet-match-20261215.md). The callers `func_1502CCFC`, `func_1510B9D0` and `func_151462C8` match their full slots. The fourth caller, [`func_150311C4`](../../conker/src/game/generated_5D2C0.c#L498), is a zero-return placeholder. Its original 280-byte frame and call at `0x150315D0` are absent. Of its 474 words, 468 differ.

`func_1515D914` remains a zero-return placeholder with 589 differing slot words. Its no-unroll candidate has a 553-word body and 344-byte frame. Recover the 601-word retail layout and 312-byte frame, then repeat the four caller checks and verify the complete linked image. Neither the selector nor `func_1515E544` receives credit here.

The private evidence is under `conker/build/game-next-function-1510b9d0-n421-private`. Production ELF SHA-256 is `069d95d0b32e8ecb583f8030ff5f3e47054cc32380c47ba9e5be57667a4b675c`. The pre-installation archive SHA-256 is `b441766dcfdbf10c87a409ef8b1bf1b85414b6b94ee63acb9c408a770821e675`.
