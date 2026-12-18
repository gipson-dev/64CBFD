# 3260 - Frame interpolation

Recovered `func_15116EA4` in `generated_142560.c`. The primary pointer at 0x80089020 is entry 76 in `D_80088C90`. The script handler `func_1509E900` writes it to record offset 0x38. The two calls in `func_15113E54` pass the record in a0 at 0x15113EE8 and 0x15113FC0.

The low half of the parameter selects a resource and frame count from `D_80089320`. On first use the callback allocates the byte range described by `D_8002AAD0` and calls `func_10004514` to transfer it. Later calls reuse that data. The frame stride rounds down to an even byte count. Each packed point contains three signed halfwords.

The current phase selects a frame and an interpolation fraction. At phase 65535 the callback uses the last frame for both inputs. It writes the positions to the vertex buffer selected by `D_800BE9C0`, adding the record offsets in X, Z, Y order. After drawing the current sample, it moves the phase toward the goal by the signed high half of the parameter and clamps overshoot.

## Verification

- IDO emitted 269 words directly from C in an 88-byte frame with ten relocations and no guards. Raw, compact and padded code matched. All 83 other compact functions retained their identities. Five pairs of links agreed.
- The preset, installer, dispatcher and both helpers match retail. Across 128 guest cases both call sites ran. The harness modeled allocation and data transfer and checked calls and writes across retail, compact, padded and linked code. It exercised 264 instructions. Valid positive counts bypass division error handling at indices 69 and 73 through 75. The comparison at 255 duplicates the branch delay instruction at 248.
- The 32-bit GCC harness reproduced the calls and outputs at -O0, -O2 and -O3. It rejected six mutations covering allocation, transfer, offsets, interpolation and both phase directions.
- Isolated and production Make builds matched the independent prediction. The audit covered 1,455 objects, 5,947 unchanged slots and 189,088 protected bytes. Symbol order stayed fixed. Production ELF SHA-256 is `fd181f47a0cbbc5b0b570d7edbd283962c6b0b86b24e28b9db078ca4a0e175f3`.
- The sibling recompilation configuration lists this function. No PC port changes, gameplay checks or hardware tests were made.

The recount gives 5,224 / 5,527 overall (94.52%) and 4,551 / 4,854 Game (93.76%). Another 27 matches reach 5,251.
