# 3278 - Actor burst

## Behavior

`func_150E0870` takes an actor, an unsigned byte slot and a context word. The retail callers at 0x15028A6C in `func_150265CC` and 0x1507DAFC in `func_1507D754` both pass context 1. The first caller remains a C placeholder. The second uses assembly.

A null actor exits immediately. The audio gate suppresses both sounds only when D_800C35EA equals 1. The effect originates 20 units above the actor. A successful probe with flag bit zero set creates a surface effect and gives the ring its contact position. The remaining effects use the elevated position. Host builds explicitly sequence random draws to preserve IDO argument evaluation order.

## Verification

IDO emits 209 of 220 words directly with a 152-byte frame. Eleven guards reorder existing instructions around the probe setup and call delay slot. All 21 relocations stayed in place and passed five link layouts. The neighboring routine was unchanged.

The ROM, raw object, padded object and private linked image agreed on 128 cases with modeled providers. The tests checked the call sequence and arguments including updated probe coordinates. They reached 216 instructions. The four unsigned conversion fallback instructions require a negative value while the draw yields 200 through 255. Native 32-bit GCC passed at -O0, -O2 and -O3 and detected seven mutations.

Private and production Make matched the independent ELF prediction. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. SHA-256 `24162588088c3bf84ae91947bca41ea8fc3d85f8abffe26b1b285edf978bc76b`.
