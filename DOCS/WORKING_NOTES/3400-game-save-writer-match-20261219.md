# Note 3400 - EEPROM save writer

## Recovery

The save writer increments the selected slot's generation modulo 2^31 and selects the highest unused page from four candidates. When writes are enabled it marks the final eight bytes of that page before sending the full record. The caller in generated_48FD0.c now declares a void return. Its object stayed byte-identical.

The 128-byte record stores the slot, generation, progress bytes and player fields. A table supplies 69 field widths. Bits are packed high first and only complete bytes are emitted. The checksum starts at 0xCC and adds bytes 2 through 127 shifted by the low two bits of each index.

## Verification

All 292 words at ROM [0x3409C, 0x3452C) match in production. The raw IDO body has the same length and needs 169 guarded adjustments. These account for register allocation and scheduling, including moving the copy counter initialization from before the width lookup to after it. The cache-hit branch follows the relocated common path. The helper call keeps its target and relocation.

Tools commit `fdc856ae` checks the linked slot against retail and exercises 192 simulated save cases. Raw and retail MIPS agreed with an independent byte and call model. Native 32-bit GCC builds at -O0 and -O2 matched the retail buffers using simulated helpers and big-endian checksum comparison. Real saves and hardware were not exercised.

The predicted ELF and isolated and production Make builds agree on SHA-256 `93c814cf6ee3e588ee345eff922462929247d7d903f9126064f0aacb197d9662`. D_800BE35B and D_8003B264 traded symbol positions. Checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes.

Total 5,353 / 5,514 (97.08%). Game 4,680 / 4,841 (96.67%). All 161 remaining differences are in Game.
