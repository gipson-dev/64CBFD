# Note 3389 - Point renderer

The view callback `func_150F9AB0` passes a display-list cursor and matrix to `func_150FB4C0`. The renderer scans 8,000 records with three truncated float components, a palette index and an intensity. It rejects depths at or below 203, clips projected coordinates and distributes intensity across four neighboring pixels.

The register save sequence, use of all 32 FPU registers, pipelined loads and paired 64-bit graphics writes identify handwritten code. The cursor is aligned before selecting its uncached alias. The apparent D_200000xx low relocations are literal store offsets. All 253 instructions and three alignment words match ROM [0x128970, 0x128D70) without guards.

Tools commit `4c168855` runs 64 full MIPS64 sweeps with sparse point tables, including the final record and readable lookahead padding. Checks cover clipping, colors, fractional weights, both cursor alignments, output canaries, return value, stack and saved integer registers. These tests use a controlled projection and do not establish gameplay or hardware behavior.

Isolated and production Make builds matched predicted ELF `d760a0c666d77aa065e252a1c7dab844762ac52447fab06c0b82d59c4b577129`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. No symbol reordering occurred.

The restoration earns zero C credit. Total C matches are 5,342 / 5,514 (96.88%). Game has 4,669 / 4,841 (96.45%). All 172 remaining differences are in Game.
