# Timed player effect requests - 2026-12-22

## Game handlers

| Function | Sole direct caller | Call address | IDO words | Alignment words |
| --- | --- | --- | ---: | ---: |
| func_150FE288 | func_150FDF38 | 0x150FE04C | 35 | 3 |
| func_150FE7D4 | func_150FE49C | 0x150FE598 | 34 | 1 |

Both callers pass the actor in the delay slot and ignore the result. Without an attachment at 0x318 the handlers return immediately. Each reloads the attachment after the first random draw and uses the player number at 0x23D as the shift count for the request mask. As in other player requests the C assumes a valid player number. The receiver func_151D8868 checks byte 5, copies eight bytes and uses byte 4 as the effect value. Bytes 1 and 7 retain their stack contents.

The first handler draws a duration of 15 through 23 and strength of 3 through 6. The second draws a duration of 20 through 32 and always uses strength 8. Retain its second random draw to preserve the sequence.

## Verification

All 69 instructions matched directly from C after resolving three calls per function. No guards were added. All 15,232 MIPS cases passed including attachment replacement, null attachment, unsigned remainder boundaries and stack padding checks. Native builds at two optimization levels passed 262,144 calls and rejected 16 mutations.

Of 1,475 objects, only the two owners changed. The complete object and ELF comparisons matched independent predictions adjusting just the symbol lengths from 152 to 140 and 140 to 136 bytes. All four alignment words remain in the linked image. The map, guard CSV and 189,088 protected bytes matched. The linked recount reached 5,603/5,603 exact with no drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port claim.
