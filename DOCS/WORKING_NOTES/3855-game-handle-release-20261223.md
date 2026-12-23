# Handle release - 2026-12-23

func_1504CB98 calls func_15052260 at 0x1504DF3C with the actor in s0 when the handle state is nonzero. This is the sole direct Game call. The caller discards the floating-point result register. There are no aligned address literals in the decompressed image.

States 1 and 3 move 40 percent toward the signed handle coordinates. State 2 moves directly to them. The vertical target is 80 units below the handle. These paths select animation 0x14 and set vertical velocity to -10. For state 4 or higher the routine clears the state when the integer part of actor + 0x28 is zero, otherwise it selects animation 0x38. Both release paths call func_1505A770.

After movement, gravity becomes 6.2. Below the water surface the routine clears gravity, vertical velocity, the current attachment state and actor byte 0x83, then sets in_water. Equality does not trigger the reset.

## Compiler and layout

Separate assignments to gravity and vertical velocity recovered the exact retail store order. IDO emitted all 106 words and seven relocation bindings in the 48-byte frame without guards. Both the private padded object and production object preserve the special -Olimit 5000 build of func_1504CB98.

Three signed halfwords replace six padding bytes at offsets 0x6C through 0x71 in struct126. A 32-bit before/after comparison preserved 98 other member offsets, size 428, alignment 4 and actor size 812. No other source references the former padding field. Production Make rebuilt the owner under both profiles with unrelated header timestamps suppressed. This was a scoped rebuild.

## Checks

Retail, raw relocated and padded MIPS each passed 7,680 cases through the caller JAL and delay slot. The tests checked the actor and both possible state records byte for byte across all 256 modes, signed coordinate limits, fractional motion, water thresholds and a movement callback that replaces the state pointer. The two helpers were intercepted to check call order and arguments. Native 32-bit tests passed 5,376 cases at each of -O0 and -O2, with mutations caught in the state boundary, height offset, water comparison and release animation. No gameplay or host-port validation was performed. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,782 word guards, unchanged. All 5,802 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 249 assembly functions occupy 209,432 bytes, including 111 frames for further caller and ABI review.
