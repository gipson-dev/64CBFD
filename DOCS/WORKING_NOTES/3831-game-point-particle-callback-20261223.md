# Point particle callback 40 - 2026-12-23

The last assembly slot in generated_113D60.c is now C. The sole aligned reference to func_150E8470 in the decompressed US image is at 0x22F048, entry 40 of D_8008A4E8. The dispatcher func_15149264 passes a struct260 pointer. The payload at +0x28 holds a position and a fractional accumulator.

A random rate scaled by D_800BE9A4 adds to the accumulator. Each iteration above 1.0 generates one particle request and consumes one unit even on allocation failure. A successful allocation receives 12 extra bytes at +0xA8. At exactly 1.0 the callback waits.

## Matching and verification

- IDO produced 236 words with a 272-byte frame and 23 relocations. Six checked entries yield 237 retail words. Two bind 0.001f to D_800A1374. The others restore a coprocessor delay nop, adjust the exit branch and move the first velocity clear alongside the other five vector clears. This raises the guard count from 93,710 to 93,716. Recovering the original setup schedule remains open.
- The compact literal pool gained four bytes. All 16 subsequent literal values were checked against retail and the existing bindings were adjusted for their new offsets. The entire padded owner object matched the previous assembly build.
- Each of retail, relocated raw and padded code passed 720 guest cases including 360 through the original dispatcher. The harness intercepted random draws, allocation and copying. Native 32-bit C passed 2,048 cases at each of -O0 and -O2 with four effective mutation controls per profile.
- Production Make rebuilt the owner. All 1,475 objects, ELF, map, binaries and 189,088 protected data bytes stayed identical. The independent US ROM check passed 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
- All 541 original slots verified. The 271 remaining assembly entries span 224,988 bytes. All 5,780 converted functions match without address drift.
