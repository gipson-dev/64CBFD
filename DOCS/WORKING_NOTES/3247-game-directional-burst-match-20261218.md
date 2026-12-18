# 3247 - Directional particle burst

Recovered `func_150FFD84` in `generated_12C1E0.c`. The retail call at 0x150FF9C0 passes position and direction pointers, a slot byte and a context word loaded in the delay slot. The caller `func_150FF840` remains a placeholder.

The burst chooses 10 to 18 particles. It keeps yaw and resets pitch to zero, converts to signed turn bytes and selects each component within ten steps of the reversed direction. Each particle receives one of styles 96 through 99, a lifetime from 10 to 22, opacity from 155 to 255, equal width and height and two independently selected flag bits. The routine consumes ten random draws per particle, even when the allocator returns null.

## Verification

- IDO emitted all 253 instructions with a 280-byte frame. The final slot includes two more alignment words. The 16-byte constant pool matches ROM offset 0x246C4C. Eight ledger rows bind its four high and low relocation pairs to the original addresses. The algorithm and register allocation require no instruction corrections.
- All 26 relocations agreed across five pairs of links. The other 15 functions in the padded object were unchanged.
- The 128 guest cases entered through the retail call and compared raw, processed, padded and linked code using modeled helpers. Coverage reached 250 instructions. The remaining three are divide-by-zero traps for fixed nonzero divisors. The native 32-bit harness passed at -O0, -O2 and -O3 and detected six mutations.
- Private and production Make agreed with the predicted ELF across 1,455 objects. Seventeen symbol entries changed order. All 5,947 other function slots and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `596e6e0bc53d2085e4edb32f29ef383faa9366f8778b360badb3ca23eecac1e7`.
- The sibling port lists the 0x3FC-byte slot. No port changes, gameplay tests or hardware tests were made.

The recount gives 5,211 / 5,527 overall (94.28%) and 4,538 / 4,854 Game (93.49%). Another 40 matches reach 5,251.
