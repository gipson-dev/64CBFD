# Angle and vector emitter dispatch - 2026-12-22

## Game slice 1CC440

| Function | Caller | Frame | Direct IDO words |
| --- | --- | ---: | ---: |
| func_151A2A14 | func_1514FCE8 at 0x1514FEB4 | 0x60 | 48 |
| func_151A2AD4 | func_1514F8F8 at 0x1514FB48 | 0x60 | 44 |
| func_151A2BD0 | func_151A2C24 via the indirect call at 0x151A2D98 | 0x18 | 21 |

The first wrapper supplies angles and length, a null direction pointer and selector one. The second supplies a vector, zero angles and length, and selector zero. Both pass 22 arguments to func_151A2C24. Its indirect call chooses between the angle callback and the existing vector callback func_151A2B84. The angle path multiplies length by one minus progress before calling func_15143794.

## Verification

All three functions matched with one call relocation each and no new guards. The padded object matched the previous object. Isolated checks covered 6,144 MIPS cases and 393,216 native calls. Native tests rejected 16 mutations. A further 256 runs through the real dispatcher and both callbacks verified 960 emissions with controlled random draws, vector conversion and final submission. Counts were 1, 2, 4 and 8.

Make preserved all 1,475 production object hashes, the map, ELF, guard CSV and 189,088 protected bytes. The linked recount reached 5,614/5,614 exact with no drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port claim.
