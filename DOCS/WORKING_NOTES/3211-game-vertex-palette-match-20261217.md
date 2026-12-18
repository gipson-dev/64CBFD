# 3211 - Vertex palette interpolation

`func_1501B660` updates RGB in the selected vertex buffer. Bits 8 through 14 of the flag select palette groups 1 through 5. Other values leave the vertex unchanged. The last valid group retains its interpolated color across skipped vertices. Alpha stays intact.

Both retail calls are in `func_15061B4C`. At 0x15061F58 the caller passes weights at sp + 0x90 and sets a2 from fp in the delay slot. At 0x15062198 it clears a2 for a shared weight and stores that weight at sp + 0x78 in the delay slot. The caller itself remains unmatched.

## Match evidence

- IDO emits all 301 words directly with a 96-byte frame. Declaring the cached RGB bytes before the interpolation fraction restores the six stack offsets. Three trailing zero words complete the slot. The 10 relocations agree with the assembly at five link layouts. The guard ledger is unchanged.
- The retail palette lengths are 4, 4, 3, 3 and 2. The 1,024 simulated cases used synthetic palettes, valid weights below 1 and both retail call sequences. Retail, raw, padded and linked forms agreed across 213 executed instructions out of 301. This replay models in-range conversions only. It does not establish behavior for out-of-range weights, hardware or gameplay.
- Native 32-bit replay passed at -O0, -O2 and -O3. Tag 65 distinguishes the correct seven-bit mask from a six-bit mask. All six deliberate changes were detected.
- Private and production Make agreed with the predicted ELF. Both neighboring functions, 1,454 other objects, 5,947 other named functions and 189,088 protected bytes stayed unchanged.
- The production ELF SHA-256 is `6d8336806fd18574b9b5822e2f2da114617550a647a65167043ead91b1623b94`. The private archive `palette-qualified.zip` has SHA-256 `32a04d2bf11c641b519a248fbb8dc181dce1afe41dbd146d1df3b78dfc0bc824`.

## Handoff

The production recount gives 5,175 / 5,527 overall (93.63%) and 4,502 / 4,854 Game (92.75%). Another 76 matches reach 5,251. The next camera investigation can start with `func_150A11C4` and `func_1512E8E0`, both called by `func_15128CB0`.
