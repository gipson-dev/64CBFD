# 3290 - Radial burst

The callback at 0x8008FA64 submits a central packet and one to three additional packets offset at radius 30. It reuses the packet, clears the enabled byte for secondary submissions and reads the origin X and Z coordinates again. Random integer draws use unsigned remainder for duration and color. The initial scale starts at 1.0 and subsequent scales start at 0.75.

## Match evidence

The 208-byte frame and 215 executable words match. Two guards exchange independent halfword stores of 0x6231 and 0x1A4D at stack offsets 0xA8 and 0xAA. The three zero words following the assembly end label are alignment. All eleven constants match ROM starting at 0x2459E8. The object-specific Make rule binds the constant pool to D_800A0F28. All 35 relocation sites agreed at five layouts. Both neighboring functions stayed unchanged.

Retail, raw C, padded C and the private Make image each passed 144 cases covering 211 executable words. Four divide-by-zero traps were unreachable with fixed nonzero divisors. Native checks at -O0, -O2 and -O3 tested a changing origin and rejected four mutations at -O2. Calls to external providers were simulated.

Production and private Make reproduced the independent ELF prediction. All 5,947 other named functions retained addresses and bytes. All 1,454 other objects and 189,088 protected bytes stayed unchanged. ELF SHA-256 `d481b01b25a0a7ad255af586fee9b9a78233bd5efbe4a640663e6ad0b23b1964`.
