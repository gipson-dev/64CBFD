# Actor shape blending

`func_1502BD84` calls `func_1517AD00` at 0x1502BEC8 with the two bytes at actor offsets 0x134 and 0x135 and the actor slot. These select the shape and transition duration. The two descriptors at 0x800A7230 identify models 0 and 58 and supply slot counts and three vertex counts each. The neighboring cache aging routine retains its original instructions and relocations.

## Cache and transition behavior

The routine tracks previous and current shapes, clamps the blend weight to one and keeps the cache entries alive for three updates. It interpolates signed XYZ coordinates into the active 16-byte vertex records and writes back each affected range. Pausing prevents weight advancement. A duration at or below zero becomes one.

When row allocation fails, retail frees successfully allocated rows and returns -1. If the previous shape cannot load, it frees the current shape and clears its pointer. The recovery preserves these paths. Tests use controlled helpers and do not establish in-game behavior.

## Verification

Tools commit `a0a2450d` includes 32-bit native checks at -O0 and -O2 and 252 MIPS comparisons using the retail argument loads and JAL. The guest test compares return values, helper calls, state, cache tables and vertex data. A deliberately changed unsupported-model return was detected.

IDO emits 510 words. The 44 guarded rows account for stack offsets, pointer registers, instruction order, branch offsets and floating-point addend order. One inserted register move and two omitted instructions put the body at 509 words. Three trailing zero words complete ROM 0x1A81B0 through 0x1A89AF. A separate audit reconstructs that slot from raw IDO output without reading the guard ledger.

Isolated Make, independent prediction and production agree at ELF SHA-256 `56c13ed1d8603e281fc3cddebdc95e6c4bc0d53dd2162b3544644e174f6ad830`. Checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes. Existing host output references the function. No host files changed.
