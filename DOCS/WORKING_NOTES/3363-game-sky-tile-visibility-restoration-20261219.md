# Note 3363 - Sky tile visibility

The sky batcher `func_15110CFC` calls `func_150A6210` at 0x1511111C. The previous C placeholder returned zero for every tile. The recovered routine tests the transformed center against the near and far limits and the horizontal and vertical margins. Accepted depths round under the active floating-point mode.

The fragment at ROM 0xD36C0 through 0xD3803 comes from the retained D3040 assembly. It saves F20 and F21 in T1 and T2, uses odd single-precision registers, and takes two non-linking jumps into `func_150A6354`. That shared epilogue restores the registers, including F21 in the return delay slot. See also [Note 2476](2476-game-vertex-transform-clip-custom-register-restoration-20261115.md).

The 81 words link exactly with four high/low relocation pairs and two jump relocations. No word guards were added. Across 275 identity-matrix tests, 72 accepted and 203 rejected through the shared return. Both saved registers survived all cases. A separate comparison entered the dispatcher tail for 512 cases with controlled matrices and external providers. The production sky batcher and a private C candidate both agreed with retail. The run included 80,496 visibility calls and 17,601 texture requests. These checks do not establish on-screen rendering.

The complete ELF prediction includes the changed function body, symbol size and a three-entry symbol and string table rotation. The isolated Make build and production reproduced SHA-256 `3e4de94c50f99a74b5287705b8904ea429ff87d2c9f2c00909906037266b2449`. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged.

This handwritten assembly restoration earns no C matching credit. Total C matches are 5,323 / 5,525 (96.34%). Game has 4,650 / 4,852 (95.84%). The non-matching batcher remains in that count.
