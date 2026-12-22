# Impact point and rotation requests - 2026-12-22

## Impact requests

Both helpers are called by func_151BB61C and func_151BBA9C. The first caller supplies the start point directly and the rotation and hit point after a surface test. The second passes stack addresses with the slot and context in the same positions.

| Helper | Retail call sites | Frame | Direct words | Relocations |
| --- | --- | ---: | ---: | ---: |
| func_151BBEE4 | 0x151BB6D0 and 0x151BBB60 | 0x50 | 54 | 3 |
| func_151BBFBC | 0x151BB758 and 0x151BBD68 | 0x48 | 46 | 4 |

func_151BBEE4 draws a header value from 5 through 20, truncates all three coordinates and passes the second unsigned draw modulo 21 plus 30 to func_151602C0. It preserves the context. func_151BBFBC scales a floating draw, uses two unsigned remainders for the shade and variation and submits zero context to func_150E7FEC. Both reuse the existing impact types.

## Verification

Private and production objects matched exactly. Tests covered all 256 slot bytes with eight draw pairs for both routines. The point changed at each random call so the test could detect reordered reads. All 4,096 MIPS and 8,192 native calls passed. Native tests rejected 16 mutations. The same six IDO pointer/integer warnings occurred before and after the change in unrelated calls to func_151BE644, func_151BE7C8 and func_151BFB2C.

Make preserved all 1,475 production object hashes, the map, ELF, guard CSV and 189,088 protected bytes. The linked recount reached 5,611/5,611 exact with no drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port claim.
