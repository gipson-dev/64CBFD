# Surface decal constructor - 2026-12-23

func_15136698 selects a kind from the four words at D_80089BAC (58 through 61). It copies the surface point, sets equal dimensions, zero velocity and unit scale, and forwards the vertex pointer to func_1513D594. Only the low byte of each option matters. A lifetime of -1 selects 300. Other lifetimes add 32 and set the timed flag. On success the constructor copies the second float to offset 0x128, where func_151368A8 uses it to update both dimensions.

The existing eleven-argument declaration agrees with the four direct Game calls. func_150265CC calls at 0x15027C50, func_1513783C at 0x15137B00, func_151AECA0 at 0x151AF244 and func_151B03B8 at 0x151B0980. The last two callers remain in assembly. No aligned address literal was found in the decompressed image.

## Compiler comparison

The first version exchanged f0 and f2 in eight words. Assigning zero velocity before unit scale gave the retail allocation. IDO now emits all 132 words, eight relocation bindings and the 216-byte frame without any guards. The private build included the separate func_15138BC0 object and jtbl_800A4350_game binding. The whole padded object matched the frozen owner.

## Checks

Retail, raw relocated and padded MIPS each passed 2,048 cases through the four JALs and their delay slots. The harness supplied synthetic inputs, intercepted random draws, allocation and copy, and checked the descriptor, arguments, return, stack and four-byte write. Cases covered four kinds, both option bytes with high bits set, random bit combinations, lifetime boundaries and allocation failure. Native 32-bit tests passed 512 cases each at -O0 and -O2 with undefined-behavior traps. Both rejected changes to duration, payload offset, random mask and resource selection. No gameplay test was run.

Production Make rebuilt the owner. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,765 existing word guards. All 5,793 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 258 assembly functions occupy 214,612 bytes, including 120 frames for further caller and ABI review.
