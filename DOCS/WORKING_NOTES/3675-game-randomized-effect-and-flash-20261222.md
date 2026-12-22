# Randomized effect and white flash - 2026-12-22

## Game slice 1028F0

Both wrappers have one direct caller, func_150D5A6C. The caller ignores both results. Each local pad preserves the original stack slots for random draws across calls.

| Function | Call address | Frame | Direct IDO words | Relocations |
| --- | --- | ---: | ---: | ---: |
| func_150D65F0 | 0x150D631C | 0x40 | 45 | 4 |
| func_150D66A4 | 0x150D62E0 | 0x30 | 35 | 3 |

The first receives two pointers from the caller's stack, a byte selector and a context. It scales the first floating draw by 100 and adds 150. Two unsigned remainders give 130 through 200 and 50 through 80. The receiver func_151A5D58 reads the second pointer as three floats and passes the first onward to func_1513C650.

The second takes a player byte from offset 0x23D, the same selector and context. It submits white RGB with intensity 200 through 255 and duration 25 through 30 to func_15182670. Both wrappers preserve the order of the random draws.

## Verification

The private padded object, including the D_800A0A3C read-only data binding, matched the production object. All 8,192 MIPS cases and 262,144 native calls passed. The native checks rejected 16 mutations across two optimization levels. No new guards.

Make preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. The progress reports changed only the two expected classifications. The linked recount reached 5,605/5,605 exact with no drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port claim.
