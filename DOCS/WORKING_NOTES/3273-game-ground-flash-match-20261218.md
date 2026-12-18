# 3273 - Ground impact and flash

## Behavior

`func_15194DC8` calls `func_1514B364` at 0x15194E3C with the position at actor offset 0x14, a surface buffer, channel 255 and group 1. The routine saves the position, then probes from 200 units above it to 200 below. A miss skips every effect and random draw.

On a hit it submits a composite burst and an oriented spray, then passes the saved position to `func_1514B034`. The flash uses the resulting coordinates with a ten-unit vertical offset. Its blue component consumes a random draw even though the result is always zero. The final three draws are sequenced explicitly so native argument evaluation order cannot change the selector.

## Verification

The original compiler profile emits 312 words with a 416-byte frame. In ROM [0x178814, 0x178CF4), 281 words match directly. The 31 guarded positions cover the probe argument schedule and flash initialization, including the exchange of f0 and f2. Four rows move the two relocations for D_800A585C. All 35 relocation sites matched across five link layouts.

The radial burst pool manifest now identifies the new function body. Its other 35 functions and the 80-byte literal pool stayed unchanged. The linked provider for the secondary effect remains a stub. The tests simulate its position update and check the original call boundary. They do not establish gameplay or visual behavior.

The 128 guest cases covered all 312 words in retail, raw, padded and linked code. Native 32-bit GCC passed 128 cases each at -O0, -O2 and -O3. All six deliberate changes were detected.

Private and production Make builds agreed with the independent ELF prediction, including 22 reordered symbol entries. The remaining 5,947 named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. SHA-256 `ac770d6e8eeadcd5326d8dfad0bfbe9f2aebcc270db9d8d56d599e88e1134366`.
