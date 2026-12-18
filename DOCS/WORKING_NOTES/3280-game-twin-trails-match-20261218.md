# 3280 - Twin trails

## Behavior

`func_150EEE00` calls `func_150EEF80` at ROM offset 0x11C2EC with its owner, selector, channel 255 and context 1. A null owner or selector above one returns zero before either random draw. The routine samples two angles, records the owner identity, and submits an 88-byte descriptor. If parent creation fails, the routine returns zero.

Success copies 68 bytes to parent offset 0x110. The two trail allocations each receive an 80-byte descriptor. Each successful allocation gets a 16-byte link carrying the refreshed owner identity, parent and trail index. The timer gets eight bytes on success. The ray and light calls still run if either trail or the timer fails. The parent is returned.

## ABI and host limits

The existing declaration in this slice passes the seventh argument to `func_15149130` as a byte count. Retail passes 8. The provider in `game/done/game_1765E0.c` declares a struct37 pointer and computes the allocation size from its address plus 0x28. The 32-bit argument agrees, but the C declarations need reconciliation before native integration. Native tests model the provider at the caller boundary. They compare initialized fields and pointer relationships. Guest runs also compare the inherited bytes in copied padding and uninitialized handle slots.

## Verification

IDO emits 234 of 259 words directly in the retail 368-byte frame. The 25 guards reorder the owner load and descriptor stores. Three rows move the high and low relocations for D_800A1818. All 19 relocations passed five link layouts. All 43 neighboring routines were unchanged.

The ROM, raw object, padded object and private Make image agreed on 144 cases covering all 259 instructions with modeled providers. Native 32-bit GCC passed at -O0, -O2 and -O3 and detected six mutations. Private and production Make matched the independent ELF prediction. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. SHA-256 `34e905d2bd447f9a17626b9d1dee04642e09e2e9c394952e2b7228d874b90939`.
