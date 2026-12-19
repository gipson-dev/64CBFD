# Note 3401 - Actor drawing and opacity passes

## Recovery

Two callers supply a display-list cursor, actor, matrix, view, parameter and pass. The renderer combines per-view and actor alpha, skips invisible actors and filters by pass. The fifth parameter is unused. The selected geometry flags, segments, matrix and direct or indirect submission determine the command stream. Exceeding the command budget returns the original cursor without undoing the writes.

The two coordinate helpers return their input cursor unchanged. Their header declarations and definitions now match the observed floating-point arguments. Of 26 rebuilt objects, 25 were byte-identical. In debugger_258ED0.c.o, replacing 44 timestamps and the recorded functions.h length (45,510 to 45,527 bytes) in .mdebug accounted for every differing byte. The linked ELF stayed identical.

## Verification

The slot at ROM [0x140C84, 0x141138) matches all 301 words. IDO emitted 298 directly. Three expected-word guards change only the temporary cursor register for the final pipe sync from v1 to v0.

Tools commit `1c71de38` checks the linked slot, both pass-through helpers, call arguments, emitted command bytes, actor preservation and overflow boundaries. Raw and linked MIPS and native 32-bit GCC builds at -O0 and -O2 passed 2,160 cases each with controlled rendering helpers. Live graphics and hardware remain untested.

The predicted ELF and isolated and production Make builds agree on SHA-256 `3061acbb2bdad2a82e768be71001ebc33108f7ee47225afccacab902e1d3dfd4`. Four symbol entries changed order. Checks preserved 5,925 other named functions, the linked contents of 1,454 other objects and 189,088 protected bytes.

Total 5,354 / 5,514 (97.10%). Game 4,681 / 4,841 (96.69%). All 160 remaining differences are in Game.
