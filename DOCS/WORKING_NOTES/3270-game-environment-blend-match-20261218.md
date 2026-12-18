# 3270 - Environment blend

## Behavior

`func_151732E0` and `func_151738C4` each have two calls to `func_151733E4` in generated_1A0790.c. The first four arguments select two rows, a context and a blend weight. The fifth selects the destination. A destination of -1 writes the live environment. Selectors 124, 125 and 127 map to rows 1, 2 and 2. Selector 126 calls `func_15173994` with the context.

The routine interpolates four color channels, four unsigned ranges and two signed values. Each signed -1 input inherits the corresponding scene value. The signed delta times the weight is divided by 4096 with truncation toward zero before adding the starting value.

## Verification

IDO unrolled the four-channel loop. All 312 words at ROM [0x1A0894, 0x1A0D74) match directly, with a 112-byte frame and 25 relocations. The existing separate compiler profile for `func_151733D8` remains intact. Both compiler outputs and the padded object preserve all four neighbors. Five link layouts agreed with retail assembly.

The 192 MIPS cases exercised 310 words. Unconditional branches skip the copies at 0x15173544 and 0x15173860. Native 32-bit GCC passed the same cases at -O0, -O2 and -O3. Four deliberately incorrect variants failed.

The private and production Make builds matched the independently predicted ELF, including eight reordered symbol entries. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. SHA-256 `001cd34de5b557d3aacc5cb74d5c488097620956d62607a93474d9da5911c9a9`.

The sibling port contains generated references in recomp_scene. This recovery covers the N64 build. No gameplay check was performed.
