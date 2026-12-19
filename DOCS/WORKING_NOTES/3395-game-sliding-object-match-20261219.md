# Note 3395 - Sliding object motion and sound

## Recovery

The callback at ROM 0x22D774 takes a single 0xA0-byte record. It marks and saves the original X and Z coordinates on first use. The low ten configuration bits select one of eight endpoint patterns or the default. Two phase bits control whether to snap to an endpoint or move toward it. The routine accelerates toward 7 or 15 units per tick and clamps the signed step on one axis at a time. Patterns 5 and 6 keep the saved X coordinate. Completion can stop an active sound and play sound 1224.

## Verification

All 296 words at ROM [0x14852C, 0x1489CC) match in the production image. IDO generated 296 words from C. The 137 guarded rows normalize register allocation, reorder stack saves and restores, and bind the jump table. All eight compiled table destinations agree with the retail table at 0x800A3198. Other owner text and relocations stayed identical.

Tools commit `43af3ceb` checks the linked slot. Linked and raw MIPS runs and native 32-bit GCC builds at -O0 and -O2 passed 648 cases each. The MIPS checks compare the full record and modeled call arguments. Live gameplay and hardware remain untested.

The predicted ELF and isolated and production Make builds agree on SHA-256 `0ef76007d783d2c1ae248d7990e09678242a5b0c44008a6b274eb172edd531fb`. Five symbol entries changed order. Checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes.

Total 5,348 / 5,514 (96.99%). Game 4,675 / 4,841 (96.57%). All 166 remaining differences are in Game.
