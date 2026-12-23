# Actor axes in func_15145740

The owner in game_16EE20.c now declares the five-argument void interface. Production still uses the original 141-word assembly. The previous commented sketch is available in a152ac1f. No conversion credit or new word guards.

## Callers

Ten C callers and one assembly caller use the same guest argument layout. The source types vary between struct17, three-float views and 32-bit address words. This establishes the o32 interface only. A native port would need consistent pointer types.

| Outputs | Game JAL sites |
| --- | --- |
| Forward only | 150F712C |
| Forward and up | 150FDDD0, 150FE350, 15199D4C, 151C08FC, 151C52B0 |
| All three | 150D8B70, 150FE898, 150FF2BC, 151C6348, 151D5A4C |

The assembly call at 151C08FC passes two stack vectors, a null fourth argument and zero radians. At 150F712C the fifth argument is already on the stack when the delay slot writes a different float at sp + 0x74. The other ten delay slots store the fifth argument at sp + 0x10.

## Calculation

ID 0x96 requires a valid actor state. With matrix physics enabled, add the signed adjustment at state + 0x80 to facing and add 1024 to the pitch at state + 0x82. Otherwise subtract the adjustment at state + 0x12 when state exists and multiply the signed byte at actor + 0x1D1 by 200 for pitch. Narrow both to signed halfwords.

Convert pitch to degrees with 360 / 65536. Pass unsigned yaw, distance 2000, degrees and the X, Z, Y pointers to func_1505A184. It halves the distance internally. For the optional up axis, use radius = 1000 sin(pitch) and components (radius cos(yaw), 1000 cos(pitch), -radius sin(yaw)). Only when up is present, repeat with the supplied radian offset added to pitch for the third axis.

## Reproduction

Run `python3 scripts/verify-15145740-axes.py` with Unicorn. Add `--object conker/build/asm-3854-private/axis.o` for the local IDO trial. The harness starts at each actual JAL with controlled arguments, runs the linked helper and trigonometry code, and checks stack restoration, helper order, untouched outputs and all components within 0.003 of independent trigonometry. It compares output bytes across builds. The test varies the offset even for unused outputs. It does not run entire callers or gameplay.

Retail, linked and private code passed 660 cases each. Mutating the pitch conversion or reading the yaw adjustment instead of matrix pitch failed the vector checks. The private axis.c and axis.o recover all 13 bindings and the 64-byte frame, but 77 words differ. In particular IDO saves f20 and keeps pitch there, while retail stores pitch at sp + 0x20, yaw at +0x24, horizontal radius at +0x30 and shifted pitch at +0x34. Resolve these lifetimes before reconsidering adoption.

The scoped production rebuild preserved all 1,475 object hashes, the map, ELF, progress files, 189,088 protected bytes and decompressed image. All 5,801 C functions and all 541 original inventory slots verified. The complete 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
