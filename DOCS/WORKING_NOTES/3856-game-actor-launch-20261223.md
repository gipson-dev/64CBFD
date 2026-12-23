# Actor launch - 2026-12-23

func_1505327C selects an actor through the source byte at +0x124. It returns if the target is disabled, stunned or attached to a handle. Otherwise it sets velocity, gravity, immunity, movement angle and animation 50, clears the source pointer at +0x218 and stores the low byte of the fourth argument at +0x232.

The routine reselects the target after animation. Retail allows a null state during the initial test but requires a valid state when it writes the launch coordinates. The fallback is the source X and Z. If a matrix palette is present and the joint index is not -1, func_15043FF0 supplies both coordinates from a 64-byte matrix. The previous sketch passed the wrong actor and rate to the animation function and omitted the joint Z write.

## Callers and compiler comparison

The two C calls are at 0x1505505C and 0x150D7D68. The three assembly calls at 0x150BDE44, 0x150CED7C and 0x150EDEB8 store the fifth argument in the delay slot. No aligned address literals were found in the decompressed image.

A separate matrix pointer and animation rate local, together with the source byte assignment before the pointer clear, reproduced all 109 instructions, eight bindings and the 80-byte frame directly from IDO. Both the private padded object and production object preserve the special -Olimit 5000 profile for func_1504CB98.

## Checks

Retail, raw relocated and padded MIPS each passed 2,448 cases through the five original JAL sites with controlled arguments. The real joint extractor handled signed fixed-point coordinates. An animation stub checked arguments and exercised state initialization and actor reselection. Tests compared both actors and both state buffers byte for byte. Native 32-bit tests passed 2,184 cases at each of -O0 and -O2 across all 26 slots with strict aliasing disabled for the existing float views of state words. Both builds caught mutations to the stun gate, rate, Z component and state byte. No gameplay or PC-port test was run.

Production Make rebuilt the owner under both profiles with unrelated dependency timestamps suppressed. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,782 word guards, unchanged. All 5,803 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 248 assembly functions occupy 208,996 bytes, including 110 frames for further caller and ABI review.
