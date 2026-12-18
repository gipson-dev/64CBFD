# 3252 - Damped effect constructor

Recovered `func_151875E0` in `generated_1B1600.c`. The constructor requests a 176-byte effect and a separate 1,920-byte array of twelve 160-byte records. If the second allocation fails, it releases the effect. Three groups of four records use different axes. The final group sets the alternate flag. The companion update and draw functions are `func_15187978` and `func_15187A98`.

The unsigned subtractions intentionally wrap before conversion to float. The routine consumes 48 draws below a step of four and 60 otherwise. The low two step bits are discarded when calculating the modulus. Lifetime variation uses a mask.

## Verification

- All 230 words match directly from IDO C after binding twelve call relocations, with no new guards. The 80-byte frame and all 31 neighboring functions match. Five pairs of links agreed.
- The two existing declarations now return void. The calls at 0x1506DEFC, 0x1506DF5C, 0x1506E1E4 and 0x150D8A98 ignore the result. The two caller objects remained byte-identical through separate mirror and production rebuilds.
- Modeled guest tests exercised 215 of 230 words across 128 cases, including both allocation failures. Unexecuted words include redundant loads or transfers, conversion paths outside the tested ranges and the divide trap. The divisor is positive on that path.
- Default 32-bit x86 GCC rounded the owner to 172 bytes. The native harness uses `-malign-double` to reproduce the target's eight-byte alignment and 176-byte size. It passed at -O0, -O2 and -O3 and rejected six mutations.
- Both builds agreed with the independently predicted image across 1,455 objects. All 5,947 other function slots and 189,088 protected bytes were preserved. No symbol entries moved. Production ELF SHA-256 is `227608442369c39ab82061f35c14e19763ea83519f3d852d2a3913d9e2d5eed1`.
- The sibling recompilation configuration already lists this function. The PC port was unchanged. No gameplay or hardware tests were performed.

The recount gives 5,216 / 5,527 overall (94.37%) and 4,543 / 4,854 Game (93.59%). Another 35 matches reach 5,251.
