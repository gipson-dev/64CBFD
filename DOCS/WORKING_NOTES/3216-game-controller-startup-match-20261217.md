# 3216 - Controller startup

The Game entrypoint `func_15007830` calls `func_15006234` at 0x150078E0 after queue setup. The recovered void signature agrees with the caller. The function retries `osContInit` until it succeeds, clears the responsive controller count, resets four sets of port defaults and adds responding ports to the existing mask.

Only ports with both CONT_JOYPORT and CONT_CARD_ON reach `osPfsInit`. The two results PFS_ERR_ID_FATAL and PFS_ERR_DEVICE trigger a motor probe. A successful probe sets the port flag before the standalone `osMotorStop` call. The ready flag is set after all four ports.

## Match evidence

- IDO emits all 170 instructions in the 152-byte frame directly from C. One zero word aligns the next slot. The assembly and C objects agree on all 47 relocations. Five link layouts passed without word guards.
- The caller and four SDK providers match retail throughout their slots. The MIPS replay covered all 170 instructions over 1,024 cases with simulated SDK results. Retail, compact, padded and linked runs agreed on call order and writes.
- Native 32-bit C passed the same fixtures at -O0, -O2 and -O3. The harness detected all six mutations. No controller hardware or gameplay was tested.
- Private and production Make matched the independently predicted ELF. All 1,455 objects were checked. All 5,947 other named functions and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `6c8fe01a8ddfd15e14ebc3350fa93d41dfec4f8a73db52131649f3c455c065ba`.

The recount gives 5,180 / 5,527 overall (93.72%) and 4,507 / 4,854 Game (92.85%). Another 71 matches reach 5,251.
