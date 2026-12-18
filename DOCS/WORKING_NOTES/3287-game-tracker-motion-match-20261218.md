# 3287 - Tracker motion

The callback at 0x8008C070 points to `func_151787AC`. It saves the previous coordinates and advances 16 units when the target is more than one unit away. This can overshoot. A target Z of -32768 selects a live float vector. The routine constructs a visibility mask and optionally starts or updates sound. It then samples the target again, adds the vertical lift and compares squared distance with 10,000. Equality shrinks the size toward 800. Greater distances grow it toward 1,600. The visibility provider `func_150A6360` remains unmatched.

## Match evidence

IDO reproduces the 200-byte frame and 251-word slot. Of 76 guards, 74 rename temporaries and two replace a branch-likely and its delay load with a normal branch and a nop. Both paths reach one shared view-limit load. The Makefile binds 2500.0f to D_800A71E4 for this object. All 15 relocation sites passed five link layouts. The ten neighboring routines stayed unchanged.

Retail, raw C, padded C and the private Make image each passed 630 replay cases. Only word 225, a duplicate load after an unconditional transfer, was unreachable. Native tests passed at -O0, -O2 and -O3 and rejected four mutations. The tests simulate the providers.

Production and private Make reproduced the independent ELF prediction. All 5,947 other named functions retained addresses and bytes. All 1,454 other objects and 189,088 protected bytes stayed unchanged. ELF SHA-256 `247819887d2074f8d5e754f1d22ae4f1664e319287248bc70dc42194ca0f7fed`.
