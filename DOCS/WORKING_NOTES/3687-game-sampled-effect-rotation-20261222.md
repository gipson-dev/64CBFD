# Sampled effect rotation - 2026-12-22

## Game slice 1F4650

func_15154C90 uses the low nibble at owner offset 0x68 to select an update method. D_8008ACC8[7] at 0x8008ACE4 (ROM 0x22F7A4) names func_151CBBE0. Its return value of 1 keeps the effect alive on both paths.

The callback compares the result of func_151CC1D4 to the cached sample at offset 0x98. Equal samples preserve both output coordinates. A changed sample updates the cache and converts the scaled difference from the lower bound to an angular offset using D_800AAEB8. func_1514373C takes the resulting angle and radius 55 and writes the sine and cosine components at offsets 0x10 and 0x14. Declaring the state pointer before sampling and computing the angular offset separately recovered the retail instruction order.

## Verification

IDO matched all 32 instructions with four relocations and no guards. The padded object matched production. The 4,608 guest cases entered through the actual effect dispatcher with both sampler paths and the real trigonometric helpers. Tests covered clamping, unchanged values, zero and signed scales and two base angles. They compared the changed coordinates against sine and cosine within 0.0002 and checked every other owner byte through offset 0xFF. Two native 32-bit builds passed 131,072 calls and rejected 16 mutations.

Make preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. The linked recount reached 5,622/5,622 exact with no drift. The 67,108,864-byte US image matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host port or gameplay test was run.

## Next sampler

The private func_151CC1D4 candidate compiles to 46 of the expected 47 words. It uses struct108 fields unk19C and unk1A0 on the midpoint path and a signed index into 0x44-byte percentage records on the other path. Retail finishes the interpolated sum before the branch and places the lower-bound comparison in its delay slot. IDO places the sum in the delay slot and shares the comparison at the join. Accounting for that schedule and both branch displacements explains all word differences. The production function remains assembly with no new guard or matching credit.
