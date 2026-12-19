# Note 3344 - Queued textured quad

`func_1517D690` drains the position queue through `func_1517D074`. Each draw uses four vertices from the active buffer. The width follows the sine and cosine of the scaled angle, while the top edge is twice the half-height above the base. The caller supplies 16 by 32 color texels followed by packed I4 alpha, totaling 640 halfwords. The full-buffer path returns the incoming cursor unchanged.

## Direct match

All 321 words in `generated_1A89B0.c` compile directly with a 144-byte frame. Saving the starting index while reading the global again for the capacity test recovers the retail register assignment. No guards or inserted words are needed for this function. The caller and all other owner slots retain their bytes and relocations. All 16 relocation sites passed seven link placements.

## Verification

MIPS replay used the retail trigonometric routines and angle constant. Native 32-bit O0 and O2 replayed the resulting sine and cosine values across 2,048 cases with five texture sizes and both buffers. The comparisons covered vertex halfwords, display commands, allocation index and returned length. Two process-specific pointers were checked before normalization. Mutating the X offset, Z offset, packed plane height or capacity test changed the results. No live rendering test was performed.

Prediction, private Make and production Make agree on ELF SHA-256 `2a0b57bab9a1486b4c6e876195e95047132b3caef05fe3edf7f1a9c0452b41db`. The prediction includes the symbol size change from 28 to 1,284 bytes and the adjacent D_8008CFA0 and D_800873B0 symbol and string table swap. All 5,947 unrelated functions and 189,088 protected bytes stayed fixed.

Total 5,306 / 5,526 (96.02%). Game 4,633 / 4,853 (95.47%).
