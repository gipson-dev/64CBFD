# Cell triangle index encoder - 2026-12-23

func_15002008 sets box dimensions to the X and Z spans and a height of 32,000. The first unsigned halfword is the number of indices. Each following index selects three vertex pointers from D_800DBE3C. Addresses at or below 0x80000000 supply a zero point. For other vertices the encoder subtracts the X and Z midpoints with signed division toward zero, leaving Y unchanged.

The box test receives all nine floats by value. Its wrapper func_15049260 previously declared both itself and func_150AAD98 void even though the caller tests v0. The assembly exits at 0x150AB19C and 0x150AB1E4 return 1 and 0. Both C files now share the 36-byte BoxTriangle type and an explicit signed result. The wrapper still emits the identical 27 words and one relocation.

Zero accepts the index. The first accepted index and gaps of 128 or more use two big-endian bytes with bit 15 set. Smaller gaps use the low byte of the signed difference. A rejected triangle leaves the previous accepted index unchanged. A zero byte terminates even an empty list. The code assumes caller-supplied ordered indices and 32-bit guest addresses.

## Evidence

The direct calls at 0x15001DC0 and 0x15001ED4 come from func_15001CEC and func_15001DE0. There were no aligned pointers to the encoder in the decompressed image. The one-based list traversal and separate corner and destination pointers reproduced all 144 words and eight relocations without guards. Both padded objects matched their baselines.

The retail, relocated raw and padded encoder each passed 512 MIPS cases through bounded windows at both calls. The actual dimension setter, triangle wrapper, assembly predicate and stream writers ran. Checks covered the aggregate at predicate entry, missing corners, negative odd midpoint sums, an empty list, gaps of 127 and 128, byte sequence, cursor and output sentinels. The 32-bit native probes used a controlled predicate and passed 448 cases at each of -O0 and -O2. Each build rejected changes to the threshold and the predicate polarity. These tests do not establish gameplay behavior.

The scoped build compiled both owners. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,782 word guards, unchanged. All 5,806 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 245 assembly functions occupy 207,492 bytes, including 107 frames for further caller and ABI review.
