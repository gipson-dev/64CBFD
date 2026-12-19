# Note 3343 - Capture scanline copy

`func_15173D00` emits copy-cycle commands for depth and color capture. Each pass loads a scanline using the framebuffer stride and the selected view width. The texture rectangles start at the requested X coordinate and target four 16-bit samples. The routine restores the framebuffer and scissor through `func_1501A680` and `func_1501A490`, then restores texture perspective.

## Direct match

The SDK macros in `generated_1A11B0.c` compile to all 379 retail words with a 32-byte frame. Placing the depth row offset before the base in the address expression recovered the original register allocation. No new guards, insertions or omissions. The sole direct caller `func_151742EC` no longer needs a return cast. Both neighboring routines retain their bytes and relocations.

## Verification

All 16 relocation sites passed seven link placements. With the two restoration helpers returning the cursor unchanged, 2,048 big-endian MIPS cases exercised four views, both framebuffers, three strides and widths across the load-block limit. Native 32-bit O0 and O2 produced the same 524,288 bytes of commands after endian conversion. Four negative controls changed rectangle width, texture origin, row selection and final perspective. Each was detected. The fixtures check command construction. No live rendering test was performed.

Private Make, production Make and the independent prediction agree on ELF SHA-256 `65f4a2ebc1750cf754304411b41f7f6607e15c419d5ac781149a0c5577f71970`. The prediction changes only this slot and its symbol size. All 5,947 unrelated functions and 189,088 protected data bytes stayed fixed.

Total 5,305 / 5,526 (96.00%). Game 4,632 / 4,853 (95.45%).
