# Note 3407 - Quad draw

## Dispatch and behavior

The factory requests descriptor 11. Its draw slot at 0x8008B4A8 + 11 * 0x34 + 8 is 0x8008B6EC (ROM 0x2301AC). Both draw paths in func_151674F8 pass the display list, node and signed view index.

The renderer computes squared distances and reverses the endpoints unconditionally. It constructs camera-facing corners with normalized cross products, truncates them into the active vertex bank and emits two triangles. A nonpositive count completes the phase without drawing. A zero normal returns before setting the phase.

## Byte comparison

IDO emits 257 of 306 words directly with the retail 296-byte frame. The 49 expected-word guards cover 41 integer register choices, six floating-point register choices during the swap and two independent address initializations. The camera pointer retains its HI16 and LO16 relocations. The padded owner preserves surrounding code and relocations.

Tools commit `848bf659` checks the linked renderer. Retail and unadjusted code each passed 512 modeled cases with controlled helper calls. Native 32-bit GCC passed the same inputs at -O0 and -O2. All 21 regression tests passed. The texture packet is opaque. Live graphics and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `5946079e6e2034531398dff0e5a4bf4bebe043eb43f0bf3e7ed39fef591018dd`. No symbol reordering occurred. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,359 / 5,513 (97.21%). Game 4,686 / 4,840 (96.82%). All 154 remaining differences are in Game with zero address drift.
