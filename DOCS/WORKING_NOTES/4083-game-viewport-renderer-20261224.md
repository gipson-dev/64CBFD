# Viewport renderer matches without guards - 2026-12-24

[func_1510B9D0](../../conker/src/game/viewport_renderer.c) now compiles separately from the vertex scroll update. Previously the scroll scale occupied the first four bytes of the shared constant pool, shifting the viewport switch by one word. The renderer now starts its table at `jtbl_800A2C2C`. The scroll code keeps its original floating-point expression at `D_800A2CC0`. Substituting a global load in a private trial grew the scroll function by one word and was discarded.

## Verification

All 56 tests passed across the viewport renderer, palette updater, light selector, viewport command helper and vertex scroll registration modules. Tools commit `3d5c3b1f` updates the renderer and palette tests for the separate source file.

- The renderer still occupies 356 words with a 0x98-byte frame. [The scroll and viewport verifier](../../scripts/verify-vertex-scroll.py) checks the independently compiled bodies, 100 ordered renderer relocations and 35 table entries. Neighboring raw function bodies and relocation sequences stayed unchanged. The resulting object preserves IDO's relocation order for the renderer. All relocation sites and bindings match the baseline.
- The viewport suite independently linked the new source and checked 5,379 guest pairs including 96 connected pairs, 4,608 native cases and four invalid prefixes. Both streams reached the same 342 words. The existing unreachable 14-word branch remains intact. The light selector tests exercise the initial distance inherited from the caller's stack. The separate scroll verifier passed 660 guest cases with 330 caller cases, plus SDK32 tests. These checks establish code behavior with bounded helpers and do not verify rendered pixels.
- Production Make ran two IDO invocations. All 1,475 objects were audited. Only the viewport owner's symbol and relocation metadata changed. The entire ELF, map, binaries, progress files and 189,088 protected Game data bytes remained identical. The follow-up dry run was current.
- The original 541 slots retain 136 assembly functions. All 5,915 linked C functions matched. The complete 67,108,864-byte US ROM matched directly and by SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 96,997 guards across 1,653 functions.
