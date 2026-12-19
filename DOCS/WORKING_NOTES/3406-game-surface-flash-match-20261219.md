# Note 3406 - Surface flash

## Dispatch and behavior

Entry 12 of D_8008A0B4 at ROM 0x22EBD4 pairs the callback with -1. The dispatcher func_15141A7C supplies three arguments. The third is unused. Missing actor data or a failed height query stops both effects. Map 20 samples a tint for all four vertices. Other maps use white.

## Direct match

IDO emits all 320 words at ROM [0x1DCB84, 0x1DD084) with a 304-byte frame and no guards. The wrapper func_1513D668 forwards the allocation result in v0. Correcting its return and pointer arguments preserved the wrapper and existing caller objects. A successful allocation receives eight motion bytes at offset 0x128. The secondary effect runs even on allocation failure.

Tools commit `ead30601` checks 512 guest cases through the actual wrapper with controlled helpers. Native 32-bit GCC passed the same inputs at -O0 and -O2. All 20 regression tests passed. Gameplay and hardware remain untested.

Of 1,455 production objects, only the owner and debugger_258ED0.c.o changed. All debugger differences were timestamps and header size in .mdebug.

The predicted, isolated Make and production ELF SHA-256 is `43386414ffba176d6cd763f8197f78dfbcbb0fc0d6390c99758b62bb5b18a6e6`. No symbol reordering occurred. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,358 / 5,513 (97.19%). Game 4,685 / 4,840 (96.80%). All 155 remaining differences are in Game with zero address drift.
