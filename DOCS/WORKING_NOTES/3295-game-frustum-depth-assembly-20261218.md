# 3295 - Frustum depth assembly restoration

The routine transforms a point into view space, checks near and far depth, then tests four side planes with separate horizontal and vertical margins. Rejection returns zero. Acceptance returns the signed depth converted with the current FCSR rounding direction. If the converted value is zero, it returns one instead.

The entry at 0x150A6360 takes a view pointer, matrix pointer, X and Y in A0–A3, then Z, horizontal margin, vertical margin and far distance at SP+0x10 through SP+0x1C. Retail uses odd FPRs for independent single-precision values. Its final failure instruction falls through into a shared return. The nonzero and promoted-zero paths branch and jump directly to that same return.

## Boundaries and accounting

The restored assembly spans ROM 0xD3810 through 0xD3967. The four words at 0x150A64B8 and 0x150A64C0 already belong to a shared assembly block. The point scan at 0x150A64C8 remains the independent 14-word C wrapper from Note 2918. Progress groups the first two blocks into a 360-byte row. Reclassifying that row removes one false C conversion. No new C match or word patch is claimed.

The aligned retail JAL census found seven sites at ROM 0x5BC44, 0x62C94, 0x8FB24, 0xAFD88, 0x140228, 0x1A5E34 and 0x1C8AF8. There were no aligned literal pointers. Computed calls remain possible.

## Verification

The compact and padded forms passed five layouts with independent changes to the near-plane address and shared return target. The production ELF agrees with retail across all 86 words and the shared return. The MIPS replay covered all 88 executed words across 604 inputs and rounding-mode combinations against a native C reference compiled at -O0, -O2 and -O3. It checks unordered side comparisons and both outcomes of the zero-depth fallback. It does not model floating-point exception flags or prove in-game rendering.

Production and private Make matched the independently predicted ELF. All 15 other object functions, 1,454 other objects, 5,947 other named functions and 189,088 protected bytes were preserved. ELF SHA-256 `624a2d1593175a6a177b168122b9bbdd0f3fe2eb41a9c0b2b83b713fde69cad8`.
