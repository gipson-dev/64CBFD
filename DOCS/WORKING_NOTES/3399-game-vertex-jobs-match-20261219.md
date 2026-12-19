# Note 3399 - Vertex jobs and coordinate transforms

## Recovery

The first pass dispatches vertex jobs through five helpers. A second pass handles active objects whose jobs did not request in-place updates. It reads X and Z from the original vertices and Y from the current buffer. Identity rotation and unit scale use signed translation. Other transforms use a matrix and truncate the results to signed 16-bit coordinates.

The alternate game_1A48C0.c supplied a control-flow reference. Retail loads established byte-sized IDs and flags, unsigned 16-bit counts and signed 16-bit coordinates. The single direct caller in game_45B80.c now declares a void return. Its rebuilt object stayed identical.

## Verification

The slot at ROM [0x1A4F44, 0x1A5440) contains 316 instructions and three padding words. The linked slot matches all 319 words. The raw candidate needs 161 guarded words for temporary registers, the opening schedule, stack locations and two commutative additions. All branch and call targets match directly.

Tools commit `f2120920` checks the production slot, dispatch arguments, transform inputs and coordinate outputs. Raw and retail MIPS runs agreed on helper traces and vertex buffers for 1,152 cases. Native 32-bit GCC builds at -O0 and -O2 reproduced the retail buffer results. The fixtures simulate helper effects. Live gameplay and hardware remain untested.

The predicted ELF and isolated and production Make builds agree on SHA-256 `e2f4aa87beeee2a689390e803c7da267bcf64602f008a7161370e2dbaf1a3226`. Symbol order stayed unchanged. Checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes.

Total 5,352 / 5,514 (97.06%). Game 4,679 / 4,841 (96.65%). All 162 remaining differences are in Game.
