# Game route node distance - 2026-12-28

[measureRouteNodeDistance](../../conker/src/game/generated_B3020.c#L467) (func_15086BD0) reads the node table once after checking both 0xFF sentinels. Computing the two 16-byte offsets separately restores the delay slot, pointer additions, signed coordinate loads and floating-point schedule. All 38 reachable words and both relocations now emit directly from C.

The US slot at 0x15086BD0 contains two consecutive returns with empty delay slots. The only remaining guard checks the delay slot at +0x94 and appends the second jr ra. Alignment supplies the final zero before func_15086C70. This retires 14 of the 15 rows in Note 720. The function still counts as guarded.

[Verification](../../scripts/verify-route-node-distance.py) covers 64 direct calls and the same 64 pairs through the original caller window at 0x15086B4C, including addition into the running distance. Missing endpoints use an unmapped table address. Valid pairs include signed halfword extremes, repeated points and slot 254. SDK32 UBSan builds at -O0, -O2 and -O3 each checked 64 results and rejected incorrect stride, coordinate product and sentinel handling. The route query regression passed 4,100 executions per image. The alias inventory passed at 793 names.

Against 8ec6a2508 both owner profiles preserved the other 69 functions, all three companions and normalized pools. Independent and production linking preserved all 1,475 fitted object hashes, ELF including 20,292 symbols, map, binary and progress CSV. The inventory retained 132 assembly entries. The complete 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
