# Line effect emitter - 2026-12-22

## Game slice 1CC440

func_151A2A14 and func_151A2AD4 call func_151A2C24 at 0x151A2ABC and 0x151A2B6C. The 22 arguments select either a direction vector or angles and a length. Both callbacks now use the same typed signature. Updating the existing vector callback func_151A2B84 changed no instructions and earns no additional credit.

The loop samples progress from zero in increments of 1/count. Each iteration uses five integer draws and three floating draws. The first three integer draws determine the first parameter and random angles. The first floating draw scales the offset. After the direction callback, the remaining draws choose the palette entry, variation, second parameter and threshold branch. The host path sequences the draws explicitly to preserve IDO's argument order. Keeping the progress increment in the palette scope restores the original branch delay slot.

## Verification

The private object matched the original after padding. IDO emitted all 186 words in a 0x100-byte frame with 18 relocations and no matching guards. The dispatcher tests checked 1,152 MIPS calls and 4,320 emissions with controlled random, vector conversion and submission functions. They covered both real callbacks, selectors 0, 1 and 255, all palette entries, signed limits and floats just below, at and above the threshold. Two native builds passed 131,072 calls and rejected 20 mutations. The wrapper regression also exercised both callers.

Tests use positive counts and valid random ranges. Retail computes the reciprocal before testing the count and divides by each range plus one. Invalid inputs were not given new behavior.

Make preserved all 1,475 production object hashes, the map, ELF, guard CSV and 189,088 protected bytes. The linked recount reached 5,615/5,615 exact with no drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port claim.
