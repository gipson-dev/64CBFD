# Zone neighbor visitor drops three bitmap guards

From 590b2ff15, [visitZoneNeighbors](../../conker/src/game/generated_B3020.c#L2501)
(func_1508B2A8) widens the unsigned byte ID before masking it.
The result still fits in signed 32 bits and keeps the signed right shift.
IDO now uses the retail bitmap pointer register directly at offsets
0x30, 0x34 and 0x48. An unsigned mask literal alone did not do this.

The recursive neighbor index still requires three register substitutions
at 0xF8, 0xFC and 0x108. The compiler matches 81 of 84 words directly.
The other 68 function bodies in the compact object were unchanged.

The visitor suite covers all 256 IDs across eight profiles and two stack
phases, recursive graph traversal, stale guards and 2,304 native cases.
The private link matched the production ELF and binary. Targeted Make
preserved 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines matched. The complete US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
