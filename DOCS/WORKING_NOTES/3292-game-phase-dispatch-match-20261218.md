# 3292 - Phase dispatch

The entry at 0x80088508 in D_800884D4 points to `func_1509D8FC`. Retail uses indirect calls at 0x1509C100 and 0x150AE180. The callback dispatches script commands by phase. Command 31 falls through to the phase-2 handler for command 30. Command 29 packs a float and four bytes. Command 28 explicitly returns 1 for an invalid preset in phase 5. Other paths leave the C result unspecified, so native tests use those calls only for side effects.

## Match evidence

IDO reproduces all 176 words with a 64-byte frame and no new guards. The 42 entries at ROM 0x243D0C match the compiled table after rebasing. The preceding table is unchanged. Five link layouts passed for all 19 external relocation sites. Five assembly PC-relative branches to internal labels were also checked against the encoded destinations. All 18 other functions in the object were unchanged.

Retail, raw C, padded C and the private Make image each passed 1,584 cases covering 174 words. Only duplicate constant loads at words 142 and 147 were unvisited. Native tests passed at -O0, -O2 and -O3 and caught four mutations at -O2. External providers were simulated.

Production and private Make reproduced the independent ELF prediction. All 5,947 other named functions retained addresses and bytes. All 1,454 other objects and 189,088 protected bytes stayed unchanged. ELF SHA-256 `0118ce1d98e75e3dadb46f57907fe9a6d918ea646df7117afd12f7060580fb05`.
