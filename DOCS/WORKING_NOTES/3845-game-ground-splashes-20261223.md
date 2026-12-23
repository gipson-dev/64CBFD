# Ground splashes around an actor - 2026-12-23

func_15136404 has one direct Game caller. The event path in func_150265CC supplies an actor, radius 90, channel and context at 0x1502872C. Its delay slot sets context to one. The caller ignores v0 and the routine establishes no return value. Both translation units now declare a void result. No aligned pointer literal was found in the decompressed US image.

The routine scales the circular area by a randomized density, initializes the ground query once and probes while the remaining count exceeds one. Each probe uses a random angle and radial distance. A miss or state 3 skips the splash. On a hit the point uses the sampled ground height. Native builds sequence the random draws explicitly to retain the order emitted by IDO.

## Compiler comparison

The 224-byte frame, 165 instructions and 18 relocations are present. Holding the vertex pointer outside the loop recovered the saved register allocation. Two guarded register fields move the area result and its only use from f22 to f20. Two guarded relocations bind the compiler's 5000.0f literal to D_800A4618. The existing func_1513A5E0 low relocation now expects compact offset 0x264 instead of 0x260. Both literal values were compared byte for byte with their original data at 0x800A4618 and 0x800A4960. Both complete padded objects matched their frozen copies.

## Checks

Retail, raw relocated and padded MIPS each passed 180 cases starting at the actual JAL. Mock helpers checked draw order, probe coordinates and limits, ground filtering and spawn arguments. Cases used null and present actors, five radii, three densities, hits, misses and three ground states. Native 32-bit tests covered null and all 256 ground states on hit and miss at -O0 and -O2 with undefined-behavior traps. Both builds rejected changes to the excluded state, depth, lifetime modulus and Z offset. No gameplay test was run.

Production Make rebuilt the owner and caller using five compiler invocations. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,769 word guards. All 5,794 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 257 assembly functions occupy 213,952 bytes, including 119 frames for further caller and ABI review.
